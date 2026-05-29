/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#ifndef TEST_HARNESS_H
#define TEST_HARNESS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int test_failures = 0;
static int test_total    = 0;

#define ASSERT_EQ(a, b) do { \
    test_total++; \
    if ((a) != (b)) { \
        fprintf(stderr, "FAIL %s:%d: expected %lld, got %lld\n", \
                __FILE__, __LINE__, (long long)(b), (long long)(a)); \
        test_failures++; \
    } \
} while (0)

#define ASSERT_STR_EQ(a, b) do { \
    test_total++; \
    if (!(a) || !(b) || strcmp((a), (b)) != 0) { \
        fprintf(stderr, "FAIL %s:%d: expected \"%s\", got \"%s\"\n", \
                __FILE__, __LINE__, (b) ? (b) : "(null)", (a) ? (a) : "(null)"); \
        test_failures++; \
    } \
} while (0)

#define ASSERT_NOT_NULL(p) do { \
    test_total++; \
    if (!(p)) { \
        fprintf(stderr, "FAIL %s:%d: expected non-null pointer\n", \
                __FILE__, __LINE__); \
        test_failures++; \
    } \
} while (0)

#define ASSERT_NULL(p) do { \
    test_total++; \
    if ((p)) { \
        fprintf(stderr, "FAIL %s:%d: expected null pointer\n", \
                __FILE__, __LINE__); \
        test_failures++; \
    } \
} while (0)

#define TEST_SUMMARY() do { \
    if (test_failures == 0) { \
        printf("OK  %d/%d tests passed\n", test_total, test_total); \
    } else { \
        printf("FAIL  %d/%d tests failed\n", test_failures, test_total); \
    } \
    return test_failures ? 1 : 0; \
} while (0)

#endif /* TEST_HARNESS_H */
