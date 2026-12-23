# SHA-256 File Integrity Checker

A C++ console program that computes a file's SHA-256 hash and checks it against an expected value, using OpenSSL.

## Build
```
g++ sha256_checker.cpp -o sha256_checker -lcrypto
```

## Run
```
./sha256_checker
```
