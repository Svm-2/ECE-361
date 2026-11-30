Run `make` to build the program.

Run `make test` to build and run the tests. The output should be:
```
PASS: 0 buckets gives NULL
PASS: empty table: create succeeds
PASS: empty table: size 0
PASS: empty table: longest chain 0
PASS: empty table: any key counted 0
PASS: one key x3: each add returns 0
PASS: one key x3: count 3
PASS: one key x3: size 1
PASS: one key x3: longest chain 1
PASS: same bucket: 5 counted 1
PASS: same bucket: 15 counted 1
PASS: same bucket: 25 (never added) counted 0
PASS: same bucket: size 2
PASS: same bucket: longest chain 2
PASS: 1..1000: all adds succeed
PASS: 1..1000: each key counted once
PASS: 1..1000: size 1000
PASS: 1..1000: keys outside range counted 0
PASS: Table 2 row 1: 1..1000, 10 buckets -> 100
PASS: Table 2 row 2: 1..1000, 1000 buckets -> 1
PASS: Table 2 row 3: 10..10000 by 10, 1000 buckets -> 10
PASS: Table 2 row 4: 10..10000 by 10, 1009 buckets -> 1
PASS: NULL: add returns -1
PASS: NULL: count 0
PASS: NULL: size 0
PASS: NULL: longest chain 0
PASS: NULL: destroy does nothing
PASS: destroy full: tables built
PASS: destroy full: 1 bucket chain is 500
PASS: destroy full: repeated key count 50, size 1
PASS: destroy full: three full tables destroyed

All tests passed.
```