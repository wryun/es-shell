# tests/builtin.es -- verify builtin functions & primitives

fn assert-error cmd snippet {
	let (ex = ()) {
		catch @ e {ex = $e} {$cmd}
		if {~ $snippet ()} {
			assert {~ $ex(1) error} $cmd throws an error
		} {
			assert {~ $ex(1) error && ~ $ex(3) *^$snippet^*} throws an error containing $snippet
		}
	}
}

test 'cd' {
	let (dir = `{mktemp -d cd-test.XXXXXX})
	unwind-protect {
		mkdir $dir/sub
		assert {~ `` \n {$es -c {cd $dir/sub; pwd}} */$dir/sub} 'cd works'

		local (home = $dir)
		assert {~ `` \n {$es -c {cd; pwd}} */$dir} 'argless cd goes home'

		local (home = ())	 assert-error {cd} 'no home directory'
		local (home = /tmp /var) assert-error {cd} 'one word'

		assert-error {cd a b} 'usage: cd'
		assert-error {cd $dir/does-not-exist} 'chdir'
		assert-error {$&cd}
		assert-error {$&cd a b}
	} {
		rm -rf $dir
	}
}

if {~ <=$&primitives limit} {
test 'limit' {
	let (output = `` \n limit)
	assert {~ $output *cputime* && ~ $output *descriptors*}

	let (output = `` \n {limit -h}) assert {~ $output *cputime*}
	assert {~ `` \n {limit descriptors} descriptors*}
	assert {~ `` \n {limit -h descriptors} descriptors*}

	# limit parsing and printing
	for ((resource set get) = (
		cputime		unlimited	unlimited
		descriptors	64	64
		coredumpsize	0	0
		cputime		2:30	150s
		cputime		1:02:03	3723s
		cputime		2m	2m
		cputime		1h	1h
		cputime		45s	45s
		filesize	4k	4k
		filesize	2m	2m
		filesize	1g	1g
	)) {
		assert {$es -c {
			limit $resource $set
			~ `^{limit $resource} <={%flatten ' ' $resource $get}
		}} $resource $set '=>' $resource $get
	}

	for (bad = (
		{limit nosuchlimit}
		{limit descriptors abc}
		{limit descriptors 10z}
		{limit cputime 1a:2}
		{limit cputime 1:-5}
		{limit cputime 1:2:-5}
		{limit cputime 1:2z}
		{limit cputime 9999999999999999999:1}
		{limit filesize 5x}
		{limit filesize 9999999999999999999g}
	)) assert-error $bad

	# hard limits
	assert {~~ `^{$es -c {
		limit descriptors 64
		limit -h descriptors 128
		limit -h descriptors
	}} 'descriptors 128'} 'hard limit'
	assert {~ `` \n {$es -c {
		limit descriptors 64
		limit -h descriptors 64
		catch @ e {echo $e} {limit descriptors 128}
	}} 'error $&limit setrlimit:'*}
}}

if {~ <=$&primitives time} {
test 'time' {
	let (stderr = `{mktemp time-stderr.XXXXXX}; foo = 0)
	unwind-protect {
		assert {~ <={time {foo = 3} >[2] $stderr} 3}
		assert {~ $foo 0}
		assert {~ `^{cat $stderr} *r*u*s*'foo=3'*}
	} {
		rm -f $stderr
	}
}}
