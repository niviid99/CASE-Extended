#!/bin/bash

clang -shared testlibrary.c -o libtest.so -O3 -Wall -Wextra
