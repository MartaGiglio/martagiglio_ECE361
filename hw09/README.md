# Homework 9 - Hash Table ADT

## Overview

This project implements a Hash Table Abstract Data Type (ADT) in C using Separate Chaining with Linked Lists.

The hash table counts how many times each key is added.

## Files

- `ht.h`: Public interface of the hash table.
- `ht.c`: Hash table implementation.
- `tests/test_ht.c`: Tests for the hash table.
- `Makefile`: Build, test, memory checking, and clean commands.

## Build

Compile the project:

```bash
make
```

## Run Tests

Execute the test suite:

```bash
make test
```

## Memory Check

Run AddressSanitizer and UndefinedBehaviorSanitizer:

```bash
make memcheck
```

## Clean

Remove generated executables:

```bash
make clean
```

## Hash Table Behavior

The hash function is:

`index = key % nbuckets`

Separate Chaining is used to handle collisions. Each bucket contains a linked list of nodes, and each node stores a key and its occurrence count.

In row 3, all keys are multiples of 10, so their remainders modulo 1000 are 0, 10, 20, ..., 990; therefore, 100 buckets are used, with 10 keys in each bucket, giving a longest chain of 10.

With 1009 buckets, the multiples of 10 from 10 to 10000 map to distinct buckets because 1009 is relatively prime to 10, resulting in a longest chain of 1.
