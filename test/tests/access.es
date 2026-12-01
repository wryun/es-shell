# tests/access.es -- verify $&access behaviors are correct

# these need improvement
# TODO: add tests for "search" behavior

test 'bogus options' {
	catch @ {} {access -n}
	assert {access /}
	assert {!access -}
	let (ex = ()) {
		catch @ e {ex = $e} {access -:}
		assert {~ $ex(1) error}
	}
}

test 'file permissions' {
	assert {access -x $es}
}

test 'access exceptions' {
	let (ex = ()) {
		catch @ e {ex = $e} {
			access -1e $es zzznonexistent
		}
		assert {~ $ex ()}
	}
	let (ex = ()) {
		catch @ e {ex = $e} {
			access -1e zzznonexistent $es
		}
		assert {~ $ex ()}
	}
	let (ex = ()) {
		catch @ e {ex = $e} {
			access -1e zzznonexistent xxxnonexistent
		}
		assert {!~ $ex ()}
	}
	let (ex = ()) {
		catch @ e {ex = $e} {
			access -n zzznonexistent -1e / .
		}
		assert {!~ $ex ()}
	}
}

test 'file types' {
	assert {access -d /}
	assert {!access -d $es}
	assert {access -c /dev/null}
	assert {!access -c /dev}

	unwind-protect {
		touch regular
		ln -s regular symbolic
		mkfifo fifo

		assert {access -f regular}
		assert {access -l symbolic}
		assert {!access -l regular}
		assert {access -f symbolic}
		assert {access -p fifo}
		assert {!access -f fifo}
		assert {!access -p regular}
	} {
		rm -f symbolic regular fifo
	}
}

test 'access search' {
	let (dir = `{mktemp -d access-search.XXXXXX})
	unwind-protect {
		# setup within $dir
		mkdir $dir/d1 $dir/d2 $dir/d3
		touch $dir/d1/noexec $dir/d2/target $dir/d3/target
		chmod 644 $dir/d1/noexec
		chmod 755 $dir/d2/target $dir/d3/target

		# search success
		assert {~ <={access -n target -1 -xf $dir/d*} $dir/d2/target}
		assert {~ <={access -n ''     -1 -d  $dir/d2} $dir/d2}
		assert {~ <={access -n $dir/d2/target -1 -xf ''} $dir/d2/target}

		# search failure
		assert {~ <={access -n zzznonexistent -1 $dir/d*} ()}
		let (ex = ()) {
			catch @ e {ex = $e} {
				access -n noexec -1e -x $dir/d*
			}
			assert {~ $ex(1) error && ~ $ex(3) *noexec*}
		}

		# invalid options
		let (ex = ()) {
			catch @ e {ex = $e} {
				access -Z /
			}
			assert {~ $ex(1) error}
		}
	} {
		rm -rf $dir
	}
}
