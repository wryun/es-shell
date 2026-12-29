# tests/syntax.es -- verify that basic syntax handling is correct

# Note the awkward-looking '{' and '}' around commands here.  This prevents
# capturing lexical bindings, so that
#
#     {want}
#
# doesn't turn into
#
#     %closure(have='garbage text';want='essentially line noise'){want}
#
# which would make tests unnecessarily annoying to write.

test 'syntactic sugar' {
	for (	(have 			want) = (
		# Control Flow
		'! cmd'			'%not {cmd}'
		'cmd &'			'%background {cmd}'
		'cmd1 ; cmd2'		'%seq {cmd1} {cmd2}'
		'cmd1 && cmd2'		'%and {cmd1} {cmd2}'
		'cmd1 || cmd2'		'%or {cmd1} {cmd2}'
		# NOTE: different whitespace from the man page
		'fn name args { cmd }'	'fn-^name=@ args{cmd}'
		# added case for * which is handled separately
		'fn name { cmd }'	'fn-^name=@ *{cmd}'

		# Input/Output Commands
		# NOTE: the <={%one file} part of these is not mentioned in the man page
		'cmd < file'		'%open 0 <={%one file} {cmd}'
		'cmd > file'		'%create 1 <={%one file} {cmd}'
		'cmd >[6] file'		'%create 6 <={%one file} {cmd}'
		'cmd >> file'		'%append 1 <={%one file} {cmd}'
		'cmd <> file'		'%open-write 0 <={%one file} {cmd}'
		'cmd <>> file'		'%open-append 0 <={%one file} {cmd}'
		'cmd >< file'		'%open-create 1 <={%one file} {cmd}'
		'cmd >>< file'		'%open-append 1 <={%one file} {cmd}'
		'cmd >[7=]'		'%close 7 {cmd}'
		'cmd >[8=9]'		'%dup 8 9 {cmd}'
		'cmd <<< string'	'%here 0 string {cmd}'
		'cmd1 | cmd2'		'%pipe {cmd1} 1 0 {cmd2}'
		'cmd1 |[10=11] cmd2'	'%pipe {cmd1} 10 11 {cmd2}'
		# readfrom/writeto handled specially below

		# Expressions
		'$#var'			'<={%count $var}'
		'$^var'			'<={%flatten '' '' $var}'
		'`{cmd args}'		'<={%backquote <={%flatten '''' $ifs} {cmd args}}'
		'``ifs {cmd args}'	'<={%backquote <={%flatten '''' ifs} {cmd args}}'
		# NOTE: these lines are missing from this section of the man page!
		'`^{cmd args}'		'<={%flatten '' '' <={%backquote <={%flatten '''' $ifs} {cmd args}}}'
		'``^ifs {cmd args}'	'<={%flatten '' '' <={%backquote <={%flatten '''' ifs} {cmd args}}}'
	)) {
		assert {~ `` \n {eval echo '{'$have'}'} '{'$want'}'} $have 'is rewritten to' $want
	}
}

test 'readfrom/writeto sugar' {
	for ((have want) = (
		'cmd1 >{ cmd2 }' '%writeto _devfd0 {cmd2} {cmd1 $_devfd0}'
		'cmd1 <{ cmd2 }' '%readfrom _devfd0 {cmd2} {cmd1 $_devfd0}'

		'< <{ cmd2 } cmd1'
			'%readfrom _devfd0 {cmd2} {%open 0 <={%one $_devfd0} {cmd1}}'
		'cmd1 > (>{ cmd2 })'
			'%writeto _devfd0 {cmd2} {%create 1 <={%one $_devfd0} {cmd1}}'
		'let (x = <{ cmd2 }) cmd1 $x'
			'%readfrom _devfd0 {cmd2} {let(x=$_devfd0)cmd1 $x}'
		'cmd1 >{ cmd2 } > /dev/null'
			'%writeto _devfd0 {cmd2} {%create 1 <={%one /dev/null} {cmd1 $_devfd0}}'
		'cmd1 > /dev/null >{ cmd2 }'
			'%writeto _devfd0 {cmd2} {%create 1 <={%one /dev/null} {cmd1 $_devfd0}}'
	)) {
		# using a totally new es forces _devfd0 specifically
		assert {~ `` \n {$es -nxc $have >[2=1]} '{'$want'}'}
	}

	# herestring from thunk should NOT parse as %readfrom
	let (thunk-herestr = `` \n {$es -nxc 'cmd1 <<< { cmd2 }' >[2=1]})
	assert {!~ $thunk-herestr '{%readfrom'*}

	for (bad = (
		'<>{foo}'
		'<> @ {foo}'
		'>> {foo}'
		'><{foo}'
		'<>>{foo}'
		'<[2]{foo}'
		'>><[3] @ {foo}'
	))
	assert {~ `` \n {$es -nc 'echo '^$bad >[2=1]} *'bad /dev/fd redirection'*} $bad 'is rejected'
}

test 'heredoc sugar' {
	let (
		# NOTE: is it a bug that this only works with the closing newline?
		have = 'cmd << tag
input
tag
'
		want = '%here 0 ''input''^\n {cmd}'
	) {
		assert {~ `` \n {eval echo '{'$have'}'} '{'$want'}'}
	}
}

test 'match sugar' {
	let (
		have = 'match $sound (
				$bc {result 3}
				($bp $bw *ow) {}
				* {
					false
				}
			)'

		# bit awkward
		want = 'local(matchexpr=$sound){'^\
				'if {~ $matchexpr $bc} {result 3} '^\
				   '{~ $matchexpr $bp $bw *ow} {} '^\
				   '{~ $matchexpr *} {false}'^\
			'}'
	) {
		assert {~ `` \n {eval echo '{'$have'}'} '{'$want'}'}
	}
}

test 'complex variables' {
	for (syntax = (
		'$()'
		'$foo'
		'$(foo bar)'
		'$(foo^$bar)'
		'$(<={foo})'
		'$(a.b)'
		'$(~~)'
	)) {
		assert {~ `` \n {eval echo '{'$syntax'}'} '{'^$syntax^'}'}
	}
}

# TODO: move this test to a better place and work out `var` itself harder
test 'var output' {
	local (x = hello)		assert {~ `` \n {var x} 'x = hello'}
	local (x = a 'b c' d)		assert {~ `` \n {var x} 'x = a ''b c'' d'}
	local (x = '*' '[a-z]')		assert {~ `` \n {var x} 'x = ''*'' ''[a-z]'''}
	local (x = '~root' 'a~b')	assert {~ `` \n {var x} 'x = ''~root'' a~b'}
}

test 'precedence' {
	for ((have want) = (
		'a || b | c'		'%or {a} {%pipe {b} 1 0 {c}}'
		'a | b || c'		'%or {%pipe {a} 1 0 {b}} {c}'
		'!a && b'		'%and {%not {a}} {b}'
		'!a || b'		'%or {%not {a}} {b}'
		'!a & b'		'%seq {%background {%not {a}}} {b}'
		'!a | b'		'%not {%pipe {a} 1 0 {b}}'  # weird
		'let (a=b) x && y'	'let(a=b)%and {x} {y}'
		'let (a=b) x || y'	'let(a=b)%or {x} {y}'
		'let (a=b) x & y'	'%seq {%background {let(a=b)x}} {y}'
		'let (a=b) x | y'	'let(a=b)%pipe {x} 1 0 {y}'
		'a && b > c'		'%and {a} {%create 1 <={%one c} {b}}'
		'a | b > c'		'%pipe {a} 1 0 {%create 1 <={%one c} {b}}'
		'a > b | c'		'%pipe {%create 1 <={%one b} {a}} 1 0 {c}'
		'> b a | c'		'%pipe {%create 1 <={%one b} {a}} 1 0 {c}'
		'let (a=b) c > d'	'let(a=b)%create 1 <={%one d} {c}'
	)) {
		assert {~ `` \n {eval echo '{'$have'}'} '{'$want'}'}
	}
}

# These %closures are relatively easy to parse, even if they aren't expected to
# be produced by normal code.
test 'valid %closures' {
	for (test = (
		{result a}
		{result a b}
		{result 'a b'}
		{result $&b}
		{result $&ref}
		{result \e^';'}
		{result 'a^()'}
		{result '()^b^c'}
		{result {}}
		{result @ {}}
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

# These %closures are either bogus, or would require full glomming to make work
# right, which is a can of worms.  Throw errors for them; they shouldn't be
# possible to produce with normal code anyway.
test 'bad %closures' {
	for (assignment = (
		'a=<={}'
		'a=$x'
		'a=$x(2)'
		'()=a'
		'(a b)=1'
		'$a=a'
		'x=a^$b'
		'{}={}'
		'{a}^{b}'
		'$&a = 1'
	)) {
		let ((status output) = <={$&backquote \n {
			$es -c 'catch @ e {echo caught $e} {''%closure('^$assignment^'){echo {ok}}''}'
		}}) {
			assert {~ $output 'caught error $&parse'*} $assignment output
			assert {~ $status 0} $assignment result
		}
	}
	for (body = (
		'a=b'
		'$&true'
	)) {
		let ((status output) = <={$&backquote \n {
			$es -c 'catch @ e {echo caught $e} {''%closure(a=b)'^$body^'''}'
		}}) {
			assert {~ $output 'caught error $&parse'*} $body body output
			assert {~ $status 0} $body body result
		}
	}
}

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
