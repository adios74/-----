#include <stdio.h>
#include "lab6.h"

void runTest(char* str) {
    printf("Строка: %s\n", str);
    checkString(str);
    printf("\n");
}

int main() {
    runTest("");
    runTest("()");
    runTest("{}");
    runTest("[]");
    runTest("<>");
    runTest("({[]})");
    runTest("({[<>]})");
    runTest("((((()))))");
    runTest("abc(def{ghi[jkl]mno}pqr)stu");
    runTest("(kjsfkgfk118!!) {shiee'''[i];}");
    runTest("<khsefh>{835625345}[bnld;fsk]<//////!!!>");
    runTest(")");
    runTest("(");
    runTest("(]");
    runTest(")({}");
    runTest("({[}])");
    runTest("(()");
    runTest("({[<>]}>)");
    runTest("(((((((((");
    runTest(")))))))))");
    runTest("({[)>}])<");
    runTest("jhdrghgh,,///...");
    runTest("!@#$%^&*");
    runTest("((({[<>]})))[({})]{<(())>}([[[]]]){}{}{}");
    runTest("() { abc [i];;;; }");
    runTest("~~~( { {}[o] 123 ; })");
    return 0;
}