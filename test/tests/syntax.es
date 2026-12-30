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
	let ((cmd output) = (
		{result hello}		'hello'
		{result a 'b c' d}	'a ''b c'' d'
		{result '*' '[a-z]'}	'''*'' ''[a-z]'''
		{result '~root' 'a~b'}	'''~root'' a~b'
		{result '%closure'}	'''%closure'''
		{result $&echo}		'$&echo'
		{result '$&echo'}	'''$&echo'''
		{result {} @ {}}	'''{}'' ''@ *{}'''

		{result %closure(a=1) {echo $a}}	'%closure(a=1){echo $a}'
		{result %closure(a=1) @ b{echo $a $b}}	'%closure(a=1)@ b{echo $a $b}'
		{result '%closure(a=1){echo $a}'}	'''%closure(a=1){echo $a}'''
	)) {
		local (x = <=$cmd)
		assert {~ `` \n {var x} 'x = '^$output}
	}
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
