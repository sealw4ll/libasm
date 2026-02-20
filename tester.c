#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdlib.h>

int ft_strlen(char *a);
char *ft_strcpy(char *dst, const char *src);
int ft_strcmp(const char *s1, const char *s2);
ssize_t ft_write(int fd, const void *buf, size_t count);
ssize_t ft_read(int fd, void *buf, size_t count);
char *ft_strdup(const char *s);


// STRLEN TESTS
int test_strlen(char *s)
{
    size_t expected = strlen(s);
    size_t actual   = ft_strlen(s);

    if (expected != actual)
    {
        printf("Mismatch!\n");
        printf("String  : \"%s\"\n", s);
        printf("Expected: %zu\n", expected);
        printf("Actual  : %zu\n", actual);
        printf("--------\n");
        return 1; // Test failed
    }
    return 0; // Test passed
}

int run_tests_strlen()
{
    int failed_tests = 0;

    failed_tests += test_strlen("");
    failed_tests += test_strlen("A");
    failed_tests += test_strlen("Hello");
    failed_tests += test_strlen("1234567890");
    failed_tests += test_strlen("Longer test string with spaces.");
    failed_tests += test_strlen("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
    if (failed_tests == 0)
    {
        printf("All tests passed for ft_strlen\n");
    }
    else
    {
        printf("%d test(s) failed for ft_strlen.\n", failed_tests);
    }
    return failed_tests;
}


//STRCPY TESTS
int test_strcpy(const char *s)
{
    char dest_expected[1024];
    char dest_actual[1024];

    char *ret_expected = strcpy(dest_expected, s);
    char *ret_actual   = ft_strcpy(dest_actual, s);

    int failed = 0;

    if (strcmp(dest_expected, dest_actual) != 0)
    {
        printf("Mismatch in copied string!\n");
        printf("Source  : \"%s\"\n", s);
        printf("Expected: \"%s\"\n", dest_expected);
        printf("Actual  : \"%s\"\n", dest_actual);
        printf("--------\n");
        failed = 1;
    }

    if (ret_actual != dest_actual)
    {
        printf("Return pointer mismatch!\n");
        printf("Source: \"%s\"\n", s);
        printf("Expected return: %p\n", (void*)dest_actual);
        printf("Actual return  : %p\n", (void*)ret_actual);
        printf("--------\n");
        failed = 1;
    }

    return failed;
}

int run_tests_strcpy()
{
    int failed_tests = 0;

    failed_tests += test_strcpy("");
    failed_tests += test_strcpy("A");
    failed_tests += test_strcpy("Hello");
    failed_tests += test_strcpy("1234567890");
    failed_tests += test_strcpy("Longer test string with spaces.");
    failed_tests += test_strcpy("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");

    if (failed_tests == 0)
        printf("All tests passed for ft_strcpy\n");
    else
        printf("%d test(s) failed for ft_strcpy.\n", failed_tests);

    return failed_tests;
}


// STRCMP TESTS
int test_strcmp_case(const char *s1, const char *s2)
{
    int expected = strcmp(s1, s2);
    int actual   = ft_strcmp(s1, s2);
    int failed = 0;

    // strcmp can return any negative/positive value, normalize to -1/0/1
    int norm_expected = (expected == 0) ? 0 : (expected < 0 ? -1 : 1);
    int norm_actual   = (actual == 0)   ? 0 : (actual < 0 ? -1 : 1);

    if (norm_expected != norm_actual)
    {
        printf("Mismatch!\n");
        printf("s1: \"%s\"\n", s1);
        printf("s2: \"%s\"\n", s2);
        printf("Expected: %d\n", expected);
        printf("Actual  : %d\n", actual);
        printf("--------\n");
        failed = 1;
    }

    return failed;
}

int run_tests_strcmp()
{
    int failed_tests = 0;

    // Identical strings
    failed_tests += test_strcmp_case("", "");
    failed_tests += test_strcmp_case("Hello", "Hello");
    failed_tests += test_strcmp_case("123", "123");

    // Empty vs non-empty
    failed_tests += test_strcmp_case("", "A");
    failed_tests += test_strcmp_case("A", "");

    // Different characters
    failed_tests += test_strcmp_case("abc", "abd");
    failed_tests += test_strcmp_case("abd", "abc");
    failed_tests += test_strcmp_case("abc", "aBc");

    // Different lengths
    failed_tests += test_strcmp_case("abc", "abcd");
    failed_tests += test_strcmp_case("abcd", "abc");

    // Symbols and numbers
    failed_tests += test_strcmp_case("!@#", "!@#");
    failed_tests += test_strcmp_case("!@#", "!@!");
    failed_tests += test_strcmp_case("123", "124");

    // uunsigned char boundary tests
    failed_tests += test_strcmp_case("\x7f", "\x80");
    failed_tests += test_strcmp_case("\x80", "\x7f");
    failed_tests += test_strcmp_case("\xff", "\x01");
    failed_tests += test_strcmp_case("abc\x7f", "abc\x80");

    if (failed_tests == 0)
    {
        printf("All tests passed for ft_strcmp\n");
    }
    else
    {
        printf("%d test(s) failed for ft_strcmp.\n", failed_tests);
    }

    return failed_tests;
}


// WRITE TESTS
int test_write_case(const char *str, int fd)
{
    ssize_t expected, actual;
    int failed = 0;

    // Save errno before call
    errno = 0;
    expected = write(fd, str, strlen(str));
    int err_expected = errno;

    errno = 0;
    actual = ft_write(fd, str, strlen(str));
    int err_actual = errno;

    if (actual != expected || err_actual != err_expected)
    {
        printf("ft_write mismatch!\n");
        printf("String: \"%s\"\n", str);
        printf("Expected return: %zd, errno: %d\n", expected, err_expected);
        printf("Actual   return: %zd, errno: %d\n", actual, err_actual);
        printf("--------\n");
        failed = 1;
    }

    return failed;
}

int run_tests_write()
{
    int failed_tests = 0;

    int testfd = open("/dev/null", O_WRONLY); // Ensure /dev/null is available for testing
    if (testfd == -1)
    {
        printf("Failed to open /dev/null for testing ft_write\n");
        return 1;
    }
    // Test empty string
    failed_tests += test_write_case("", testfd);

    // Test single character
    failed_tests += test_write_case("A", testfd);

    // Test normal string
    failed_tests += test_write_case("Hello, ft_write!\n", testfd);

    // Test longer string
    failed_tests += test_write_case("This is a longer test string to write to stdout.\n", testfd);

    //test invalid fd
    failed_tests += test_write_case("1234567890", 20);

    //test negative fd
    failed_tests += test_write_case("Negative fd test", -1);

    //test stdout
    failed_tests += test_write_case("Writing to stdout for write test.\n", STDOUT_FILENO);

    //test stderr
    failed_tests += test_write_case("Writing to stderr for write test.\n", STDERR_FILENO);

    // Test count=0 case
    ssize_t r1 = write(testfd, "ignored", 0);
    ssize_t r2 = ft_write(testfd, "ignored", 0);
    if (r1 != r2) printf("ft_write count=0 mismatch: expected %zd got %zd\n", r1, r2);

    if (failed_tests == 0)
    {
        printf("All tests passed for ft_write\n");
    }
    else
    {
        printf("%d test(s) failed for ft_write.\n", failed_tests);
    }
    close(testfd);

    return failed_tests;
}


// READ TESTS
int test_read_case(const char *input, ssize_t len, int fd)
{
    ssize_t expected, actual;
    int failed = 0;
    char buffer_expected[1024];
    char buffer_actual[1024];

    if (len > sizeof(buffer_expected) - 1) len = sizeof(buffer_expected) - 1;

    // Write test data to a temporary file if fd is valid and writable
    int tmpfd = -1;
    if (fd >= 0) {
        tmpfd = open("/tmp/ft_read_test.tmp", O_CREAT | O_RDWR | O_TRUNC, 0600);
        if (tmpfd == -1) {
            perror("Failed to create temp file for ft_read test");
            return 1;
        }
        write(tmpfd, input, len);
        lseek(tmpfd, 0, SEEK_SET); // rewind for reading
        fd = tmpfd;
    }

    errno = 0;
    expected = read(fd, buffer_expected, len);
    int err_expected = errno;

    if (tmpfd != -1) lseek(fd, 0, SEEK_SET); // rewind for ft_read

    errno = 0;
    actual = ft_read(fd, buffer_actual, len);
    int err_actual = errno;

    // Compare results
    if (actual != expected || err_actual != err_expected ||
        (actual > 0 && memcmp(buffer_expected, buffer_actual, actual) != 0))
    {
        printf("ft_read mismatch!\n");
        printf("Expected return: %zd, errno: %d\n", expected, err_expected);
        printf("Actual   return: %zd, errno: %d\n", actual, err_actual);
        if (actual > 0)
        {
            printf("Expected data: \"%.*s\"\n", (int)expected, buffer_expected);
            printf("Actual   data: \"%.*s\"\n", (int)actual, buffer_actual);
        }
        printf("--------\n");
        failed = 1;
    }

    if (tmpfd != -1) close(tmpfd);
    return failed;
}

int run_tests_read()
{
    int failed_tests = 0;

    // Test normal read from file
    failed_tests += test_read_case("Hello, ft_read!\n", 15, 0); // using stdin (manual input)  

    // Test longer string
    failed_tests += test_read_case("This is a longer test string to read from a file descriptor.\n", 70, 0);

    // Test invalid fd
    failed_tests += test_read_case("Invalid FD test", 15, 20);

    // Test negative fd
    failed_tests += test_read_case("Negative fd test", 16, -1);

    if (failed_tests == 0)
    {
        printf("All tests passed for ft_read\n");
    }
    else
    {
        printf("%d test(s) failed for ft_read.\n", failed_tests);
    }

    return failed_tests;
}


// STRDUP TESTS
int test_strdup_case(const char *input)
{
    char *expected = NULL;
    char *actual   = NULL;
    int failed = 0;

    errno = 0;
    expected = strdup(input);
    int expected_errno = errno;

    errno = 0;
    actual = ft_strdup(input);
    int actual_errno = errno;

    if (expected == NULL && actual == NULL)
    {
        if (expected_errno != actual_errno)
        {
            printf("Mismatch errno!\n");
            printf("Input: \"%s\"\n", input);
            printf("Expected errno: %d\n", expected_errno);
            printf("Actual errno  : %d\n", actual_errno);
            printf("--------\n");
            failed = 1;
        }
    }
    else if (expected == NULL || actual == NULL)
    {
        printf("Mismatch NULL return!\n");
        printf("Input: \"%s\"\n", input);
        printf("Expected: %p\n", expected);
        printf("Actual  : %p\n", actual);
        printf("--------\n");
        failed = 1;
    }
    else
    {
        if (strcmp(expected, actual) != 0)
        {
            printf("Mismatch content!\n");
            printf("Input: \"%s\"\n", input);
            printf("Expected: \"%s\"\n", expected);
            printf("Actual  : \"%s\"\n", actual);
            printf("--------\n");
            failed = 1;
        }

        // Ensure different memory addresses
        if (expected == actual)
        {
            printf("Memory not duplicated (same pointer)!\n");
            printf("Input: \"%s\"\n", input);
            printf("--------\n");
            failed = 1;
        }
    }

    free(expected);
    free(actual);

    return failed;
}

int run_tests_strdup()
{
    int failed_tests = 0;

    // Basic cases
    failed_tests += test_strdup_case("");
    failed_tests += test_strdup_case("a");
    failed_tests += test_strdup_case("Hello");
    failed_tests += test_strdup_case("123");
    failed_tests += test_strdup_case("!@#$%^&*()");
    failed_tests += test_strdup_case("Long string test with multiple words.");
    failed_tests += test_strdup_case("hello\tworld\nwith\tspecial\ncharacters");

    // Long string
    char long_str[10000];
    memset(long_str, 'A', sizeof(long_str) - 1);
    long_str[9999] = '\0';
    failed_tests += test_strdup_case(long_str);

    if (failed_tests == 0)
        printf("All tests passed for ft_strdup\n");
    else
        printf("%d test(s) failed for ft_strdup.\n", failed_tests);

    return failed_tests;
}

int main()
{
    int failed_strlen = run_tests_strlen();
    int failed_strcpy = run_tests_strcpy();
    int failed_strcmp = run_tests_strcmp();
    int failed_write = run_tests_write();
    int failed_read = run_tests_read();
    int failed_strdup = run_tests_strdup();
    printf("\nSummary:\n");
    printf("ft_strlen: %d test(s) failed\n", failed_strlen);
    printf("ft_strcpy: %d test(s) failed\n", failed_strcpy);
    printf("ft_strcmp: %d test(s) failed\n", failed_strcmp);
    printf("ft_write : %d test(s) failed\n", failed_write);
    printf("ft_read  : %d test(s) failed\n", failed_read);
    printf("ft_strdup : %d test(s) failed\n", failed_strdup);
    printf("Total: %d test(s) failed\n", failed_strlen + failed_strcpy + failed_strcmp + failed_write + failed_read + failed_strdup);

    return 0;
}