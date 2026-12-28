/* closure.c -- operations on bindings, closures, lambdas, and thunks ($Revision: 1.1.1.1 $) */

#include "es.h"
#include "gc.h"

/*
 * Closure garbage collection support
 */

DefineTag(Closure, static);

extern Closure *mkclosure(Tree *tree, Binding *binding) {
	gcdisable();
	Ref(Closure *, closure, gcnew(Closure));
	closure->tree = tree;
	closure->binding = binding;
	gcenable();
	RefReturn(closure);
}

static void *ClosureCopy(void *op) {
	void *np = gcnew(Closure);
	memcpy(np, op, sizeof (Closure));
	return np;
}

static size_t ClosureScan(void *p) {
	Closure *closure = p;
	closure->tree = forward(closure->tree);
	closure->binding = forward(closure->binding);
	return sizeof (Closure);
}

static char *doconcat(Tree *word0) {
	if (word0 == NULL)
		return NULL;
	switch (word0->kind) {
	case nWord: case nQword:
		return word0->u[0].s;
	case nConcat: {
		char *result = NULL;
		Ref(Tree *, word, word0);
		Ref(char *, l, doconcat(word->u[0].p));
		Ref(char *, r, doconcat(word->u[1].p));
		if (l != NULL && r != NULL)
			result = str("%s%s", l, r);
		RefEnd3(r, l, word);
		return result;
	}
	default:
		fail("$&parse", "bad definition in %%closure: %T", word0);
	}
}

static char *getrefid(Tree *defn) {
	if (defn == NULL || defn->kind != nList)
		return NULL;
	if (defn->u[0].p == NULL || defn->u[0].p->kind != nPrim)
		return NULL;
	if (!streq(defn->u[0].p->u[0].s, "ref"))
		return NULL;
	if (defn->u[1].p == NULL)
		return NULL;
	defn = defn->u[1].p->u[0].p;
	if (defn == NULL || (defn->kind != nWord && defn->kind != nQword))
		return NULL;
	return defn->u[0].s;
}

static Binding *extract(Tree *tree0, Binding *bindings0, Dict **refdictp) {
	Ref(Binding *, bindings, bindings0);
	Ref(Tree *, tree, tree0);

	for (; tree != NULL; tree = tree->u[1].p) {
		assert(tree->kind == nList);
		if (tree->u[0].p != NULL) {
			char *name, *refid;
			Ref(Tree *, defn, tree->u[0].p);
			Ref(List *, list, NULL);

			assert(defn->kind == nAssign);
			name = doconcat(defn->u[0].p);
			if (name == NULL)
				fail("$&parse", "bad variable name in %%closure: %T", defn->u[0].p);
			bindings = mkbinding(name, NULL, bindings);
			if ((refid = getrefid(defn->u[1].p)) != NULL) {
				Binding *ref;
				if ((ref = dictget(*refdictp, refid)) != NULL) {
					bindings = ref;
					RefPop2(list, defn);
					continue;
				} else
					*refdictp = dictput(*refdictp, refid, bindings);
				defn = defn->u[1].p->u[1].p;
			}

			if (defn->u[1].p != NULL && defn->u[1].p->kind == nLambda) {
				Term *term = mkterm(NULL, mkclosure(defn->u[1].p, NULL));
				list = mklist(term, NULL);
			} else {
				for (defn = defn->u[1].p; defn != NULL; defn = defn->u[1].p) {
					Term *term;
					Ref(Tree *, word, defn->u[0].p);
					assert(defn->kind == nList);
					switch (word->kind) {
					case nConcat: {
						char *s = doconcat(word);
						if (s == NULL) {
							RefPop(word);
							continue;
						}
						term = mkstr(s);
						break;
					}
					case nQword:
						/* eagerly parse sub-closures so they
						 * have access to the enclosing $&ref scope.
						 * boy, do I dislike %closure syntax! */
						if (isclosurestr(word->u[0].s)) {
							Closure *c;
							Ref(Closure *volatile, sub, NULL);
							ExceptionHandler
								Ref(Tree *, np, parsestring(word->u[0].s));
								if (np != NULL)
									sub = extractbindingsinrefscope(np, refdictp);
								RefEnd(np);
							CatchException (e)
								if (!termeq(e->term, "error"))
									throw(e);
							EndExceptionHandler
							c = sub;
							RefEnd(sub);
							if (c != NULL) {
								term = mkterm(NULL, c);
								break;
							}
						}
						FALLTHROUGH;
					case nWord:
						term = mkstr(word->u[0].s);
						break;
					case nPrim: case nLambda: case nThunk:
						term = mkterm(NULL, mkclosure(word, NULL));
						break;
					case nClosure:
						term = mkterm(NULL, extractbindingsinrefscope(word, refdictp));
						break;
					default:
						fail("$&parse", "bad definition in %%closure: %T\n", defn);
					}
					list = mklist(term, list);
					RefEnd(word);
				}
				list = reverse(list);
			}
			bindings->defn = list;
			RefEnd2(list, defn);
		}
	}

	RefEnd(tree);
	RefReturn(bindings);
}

extern Closure *extractbindingsinrefscope(Tree *tree0, Dict **refdictp) {
	Closure *result;
	Ref(Tree *, tree, tree0);
	Ref(Binding *, bindings, NULL);

	assert(tree != NULL);
	if (tree->kind == nList && tree->u[1].p == NULL)
		tree = tree->u[0].p;

	switch (tree->kind) {
	case nClosure:
		do {
			bindings = extract(tree->u[0].p, bindings, refdictp);
			tree = tree->u[1].p;
			if (tree == NULL)
				fail("$&parse", "null body in %%closure");
			if (tree->kind == nList && tree->u[1].p == NULL)
				tree = tree->u[0].p;
		} while (tree->kind == nClosure);
		if (tree->kind != nThunk && tree->kind != nLambda)
			fail("$&parse", "bad body in %%closure: %T", tree);
		break;
	case nConcat: {
		Tree *t = tree;
		while (t != NULL && t->kind == nConcat)
			t = t->u[0].p;
		if (t == NULL || t->kind != nPrim)
			fail("$&parse", "bad closure: %T", tree);
		break;
	}
	case nThunk: case nLambda: case nPrim: case nList:
		break;
	default:
		fail("$&parse", "bad closure: %T", tree);
	}
	result = mkclosure(tree, bindings);
	RefEnd2(bindings, tree);
	return result;
}

extern Closure *extractbindings(Tree *tree0) {
	Closure *result;
	Ref(Tree *, tree, tree0);
	Ref(Dict *, refdict, mkdict());
	result = extractbindingsinrefscope(tree, &refdict);
	RefEnd2(refdict, tree);
	return result;
}


/*
 * Binding garbage collection support
 */

DefineTag(Binding, static);

extern Binding *mkbinding(char *name, List *defn, Binding *next) {
	assert(next == NULL || next->name != NULL);
	validatevar(name);
	gcdisable();
	Ref(Binding *, binding, gcnew(Binding));
	binding->name = name;
	binding->defn = defn;
	binding->next = next;
	gcenable();
	RefReturn(binding);
}

extern Binding *reversebindings(Binding *binding) {
	if (binding == NULL)
		return NULL;
	else {
		Binding *prev, *next;
		prev = NULL;
		do {
			next = binding->next;
			binding->next = prev;
			prev = binding;
		} while ((binding = next) != NULL);
		return prev;
	}
}

static void *BindingCopy(void *op) {
	void *np = gcnew(Binding);
	memcpy(np, op, sizeof (Binding));
	return np;
}

static size_t BindingScan(void *p) {
	Binding *binding = p;
	binding->name = forward(binding->name);
	binding->defn = forward(binding->defn);
	binding->next = forward(binding->next);
	return sizeof (Binding);
}
