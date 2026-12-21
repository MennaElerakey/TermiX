#!/bin/sh
# smoke test: feeds a few commands to the shell and prints what comes back
BIN=../termix
cd "$(dirname "$0")" || exit 1
printf 'pwd\ncd /tmp\npwd\ncd\necho hello > /tmp/termix_test.txt\ncat /tmp/termix_test.txt\nls | wc -l\nexit\n' | "$BIN"
