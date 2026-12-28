# tests/closure.es -- verify the fiddly bits around %closures

# %closures are a fairly unique beast within es: they are binding-command-like
# objects which, unlike the other binders, comprise arbitrary Terms.  This means
# they can appear anywhere a Term can, like the right-hand side of an
# assignment, but what they can validly contain is restricted only to "pure"
# data -- e.g., no variable references or function calls.
#
# %closures are also unique for their use of $&ref to denote shared bindings.

# These %closures are valid and sensible, even if normal code won't produce them
test 'valid %closure syntax' {
	for (test = (
		{result a}
		{result a b}
		{result 'a b'}
		{result $&b}
		{result $&ref}
		{result \e^';'}
		{result 'a^()'}
		{result '()^b^c'}
		{result '%closure(){}'}
		{result '%closure()@ *{}'}
	)) {
		local (a = <=$test)
		let (name = <={~~ <={%var a} 'a = '*})
		let (
			c = `` \n {$es -c '''%closure(a='^$a^'){echo {}}''' >[2=1]}
			l = `` \n {$es -c 'let (a='^$a^'){echo {}}'}
		) {
			assert {~ $^c $^l} $name
		}
	}
}

# These %closures are bogus.  Throw errors for them; they shouldn't be possible
# to produce with normal code, but we never want the shell to crash.
test 'bad %closure syntax' {
	for (assignment = (
		'a=<={}'
		'a=$x'
		'a=$x(2)'
		'()=a'
		'(a b)=1'
		'$a=a'
		'x=a^$b'
		'{}={}'
		'$&a = 1'
		'a={}'
		'a=@ {}'
		'fn foo {}'
	)) {
		let ((status output) = <={$&backquote \n {
			$es -c 'catch @ e {echo caught $e} {''%closure('^$assignment^'){echo {ok}}''}'
		}}) {
			assert {~ $output 'caught error es:glom'*} $assignment output
			assert {~ $status 0} $assignment result
		}
	}
	for (body = (
		'a=b'
		'$&true'
		' echo $a'
		'{echo $a} = foo'
		'{echo $a}^foo'
	)) {
		let ((status output) = <={$&backquote \n {
			$es -c 'catch @ e {echo caught $e} {''%closure(a=b)'^$body^'''}'
		}}) {
			assert {~ $output 'caught error $&parse'*} $body body output
			assert {~ $status 0} $body body result
		}
	}
}

# make sure unquoted %closure syntax behaves as expected in context
test '%closure words' {
	let (f = %closure(a = 1) {result $a}) {
		assert {~ <=$f 1} '%closure can be on the rhs of an assignment'
		assert {~ $f '%closure(a=1){result $a}'} '%closure prints sensibly'
	}
	let (r = <=%closure(a=1) %closure(b=2) {result $a $b}) {
		assert {~ $r(1) 1 && ~ $r(2) 2} 'nested %closures parse and nest'
	}
	let (a = outer)
	let (r = <=%closure(b = inner) {result $a $b}) {
		assert {~ $r(1) inner && ~ $r(2) ()} '%closure ignores lexical context'
	}
	let (r = <=%closure(a = (x y)^z){result $a}) {
		assert {~ $r(1) xz && ~ $r(2) yz && ~ $r(3) ()} 'concatenation in %closures work'
	}
}

# make sure closures are quoted only when we want them to be
test '%closure quoting' {
	let (p = $&echo) assert {~ {$p} '%closure(p=$&echo){$p}'} 'primitive is unquoted'

	local (f = {result $z}; g = @ {result $z}) {
		let (x = $f)
		assert {~ {} '%closure(x=''{result $z}''){}'} 'thunk closure is quoted'
		let (x = $g)
		assert {~ {} '%closure(x=''@ *{result $z}''){}'} 'lambda closure is quoted'
		let (str-f = `` \n {var f}) {
			let (z = captured) {
				f = ()
				eval $str-f
				assert {~ <=$f ()} 'no accidental capture in quoted closure'
			}
		}
	}

	let (a = z) let (c = {}) let (d = {}) {
		assert {~ $d '%closure(a=$&ref '*' z;c=%closure(a=$&ref '*'){}){}'}
	}
	let (b = '%closure(a=z){}') let (d = {}) {
		assert {~ $d '%closure(b=''%closure(a=z){}''){}'}
	}
}

# Things which almost look like closures but aren't, which should not be mangled
test 'almost-%closures' {
	for (env-str = (
		'{"a": 2, "url": "http://zombo.com?q1=a&q2=b"}'
		'%closure(s are cool!)'
		'@user {here; there}'
	)) {
		let (output = `` \n {local (s = $env-str) $es -c 'echo $s'})
		assert {~ $output $env-str} env str $output is not mangled
	}
	local (fn-%closurefoo = @ {echo hello})
	let (output = `` \n {$es -c '''%closurefoo'''}) {
		assert {~ $output hello} '"%closure" can be evaluated'
	}
}

# make sure nested %closures don't get split across a print/parse cycle
test 'split %closure' {
	let (do-test = ()) {
		let (s = one)
		let (
			fn assertion-one {
				assert {~ $s one}
				s = two
			}
			fn assertion-two {
				assert {~ $s two}
				s = one
			}
		)
		do-test = @ {$*}

		do-test = `` \n {echo $do-test}
		$do-test assertion-one
		$do-test assertion-two
		$do-test assertion-one
		$do-test assertion-two
	}
}

# make sure %closures don't get split across the environment
test 'environment split %closure' {
	local (test-one = (); test-two = ()) {
		let (s = one) {
			test-one = {
				echo -n $s
				s = two
			}
			test-two = {
				echo -n $s
				s = one
			}
		}
		assert {~ `{$es -c '$test-one; $test-two; $test-one; $test-two'} onetwoonetwo}
	}
}

# make sure a circular %closure doesn't explode
test 'recursive %closure' {
	let (do-test = ()) {
		let (results = ()) {
			results = {result fum}
			results = $results {result foe <={$results(1)}}
			results = $results {result fie <={$results(2)}}
			results = $results {result fee <={$results(3)}}
			do-test = {$results(4)}
		}
		do-test = `` \n {echo $do-test}
		for (got = <=$do-test; want = fee fie foe fum)
			assert {~ $got $want}
	}
}
