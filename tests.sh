#!/bin/sh
# Compare hsh with sh: standard output, error output and exit status.
# Usage: ./tests.sh (after compiling hsh)

cd "$(dirname "$0")" || exit 1
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
fail=0

# check NAME INPUT: feed INPUT to both shells and compare the results
check()
{
	printf "$2" | /bin/sh >"$tmp/out1" 2>"$tmp/err1"
	echo "status $?" >>"$tmp/out1"
	printf "$2" | ./hsh >"$tmp/out2" 2>"$tmp/err2"
	echo "status $?" >>"$tmp/out2"
	sed 's|^/bin/sh: |./hsh: |' "$tmp/err1" >"$tmp/err3"
	if cmp -s "$tmp/out1" "$tmp/out2" && cmp -s "$tmp/err3" "$tmp/err2"
	then
		echo "OK   $1"
	else
		echo "FAIL $1"
		fail=1
	fi
}

touch "$tmp/noexec"

check "empty input" ""
check "only spaces" "   \n\t\n  "
check "full path" "/bin/ls\n"
check "no final newline" "/bin/ls"
check "several lines" "/bin/ls\n/bin/ls\n"
check "arguments" "/bin/ls -l /usr\n"
check "extra spaces" "   /bin/ls \t -a   \n"
check "PATH" "ls -l\n"
check "not found" "qwerty\n"
check "not found, line 3" "\nls\nqwerty\n"
check "path not found" "/bin/qwerty\n"
check "directory" "/tmp\n"
check "permission denied" "$tmp/noexec\n"
check "failing command" "ls /qwerty\n"
check "exit" "exit\nls\n"
check "exit after error" "ls /qwerty\nexit\n"
check "success after error" "qwerty\nls\n"

exit $fail
