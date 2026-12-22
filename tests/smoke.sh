#!/bin/sh
# Smoke test for TermiX: sends commands to the shell and checks the output.
cd "$(dirname "$0")/.." || exit 1
BIN=./termix
pass=0
fail=0

# check "test name" "commands (use \n between lines)" "text expected in the output"
check() {
    out=$(printf '%b\nexit\n' "$2" | $BIN 2>&1)
    if printf '%s' "$out" | grep -q -- "$3"; then
        echo "PASS: $1"
        pass=$((pass + 1))
    else
        echo "FAIL: $1"
        fail=$((fail + 1))
    fi
}

rm -f /tmp/termix_t.txt
check "external command"         "echo hello"                              "hello"
check "unknown command"          "nosuchcmd"                               "No such file or directory"
check "empty input"              ""                                        "TermiX Stopped!"
check "cd and pwd"               "cd /tmp\npwd"                            "/tmp"
check "cd to missing folder"     "cd /xyz"                                 "No such file or directory"
check "output redirection"       "echo hi > /tmp/termix_t.txt\ncat /tmp/termix_t.txt" "hi"
check "input redirection"        "cat < /tmp/termix_t.txt"                 "hi"
check "pipe"                     "echo hello world | wc -w"                "2"
check "three-stage pipe"         "echo abc | cat | wc -c"                  "4"
check "pipe syntax error"        "ls |"                                    "syntax error"
check "background command"       "sleep 1 &"                               "\[started\]"
rm -f /tmp/termix_t.txt



mkdir -p /tmp/termix_bin
printf '#!/bin/sh\necho from-path\n' > /tmp/termix_bin/mycmd
chmod +x /tmp/termix_bin/mycmd
check "export and \$VAR"         'export TERMIX_X=hello\necho $TERMIX_X'  "hello"
check "\${VAR} with text around" 'export TERMIX_A=xyz\necho pre${TERMIX_A}post' "prexyzpost"
check "unset a variable"         'export TERMIX_B=gone\nunset TERMIX_B\necho [$TERMIX_B]' "\[\]"
check "extend \$PATH"            'export PATH=$PATH:/tmp/termix_bin\nmycmd' "from-path"
check "export without a value"   "export oops"                             "usage"
rm -rf /tmp/termix_bin


echo "Passed: $pass, Failed: $fail"
[ "$fail" -eq 0 ]
