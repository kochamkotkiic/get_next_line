#include "get_next_line.h"
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

/* Test cases:
 * 1. Normal file with normal lines
 * 2. Empty file
 * 3. File with one very long line (>10000 chars)
 * 4. File with only newlines
 * 5. File with no newline at the end
 * 6. Multiple file descriptors simultaneously
 * 7. Standard input (stdin)
 * 8. Invalid file descriptor
 * 9. Reading from a directory (should fail)
 * 10. Pipe input
 */

void test_normal_file(void)
{
	printf("\n=== TEST 1: Normal file with normal lines ===\n");
	int fd = open("test_normal.txt", O_RDONLY);
	if (fd < 0)
	{
		printf("Error opening test file. Make sure to create it first.\n");
		return;
	}

	char *line;
	int line_count = 0;

	printf("Reading lines:\n");
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("Line %d: %s", ++line_count, line);
		if (!strchr(line, '\n'))
			printf("\n");
		free(line);
	}

	close(fd);
	printf("Total lines read: %d\n", line_count);
	printf("Expected: All lines from the file, each ending with \\n except possibly the last line\n");
}

void test_empty_file(void)
{
	printf("\n=== TEST 2: Empty file ===\n");
	int fd = open("test_empty.txt", O_RDONLY);
	if (fd < 0)
	{
		printf("Error opening test file. Make sure to create it first.\n");
		return;
	}

	char *line = get_next_line(fd);
	if (line == NULL)
		printf("Result: NULL (correct)\n");
	else
	{
		printf("Result: \"%s\" (should be NULL for empty file)\n", line);
		free(line);
	}

	close(fd);
	printf("Expected: NULL\n");
}

void test_long_line(void)
{
	printf("\n=== TEST 3: File with one very long line ===\n");
	int fd = open("test_long_line.txt", O_RDONLY);
	if (fd < 0)
	{
		printf("Error opening test file. Make sure to create it first.\n");
		return;
	}

	char *line = get_next_line(fd);
	if (line != NULL)
	{
		size_t len = strlen(line);
		printf("Line length: %zu characters\n", len);
		printf("First 50 chars: %.50s\n", line);
		printf("Last 50 chars: %s\n", len > 50 ? line + len - 50 : line);
		free(line);
	}
	else
		printf("Result: NULL (failed to read long line)\n");

	close(fd);
	printf("Expected: The entire long line, regardless of BUFFER_SIZE\n");
}

void test_only_newlines(void)
{
	printf("\n=== TEST 4: File with only newlines ===\n");
	int fd = open("test_newlines.txt", O_RDONLY);
	if (fd < 0)
	{
		printf("Error opening test file. Make sure to create it first.\n");
		return;
	}

	char *line;
	int line_count = 0;

	while ((line = get_next_line(fd)) != NULL)
	{
		printf("Line %d: %s", ++line_count, line);
		if (strcmp(line, "\n") != 0)
			printf(" (should be just a newline)\n");
		free(line);
	}

	close(fd);
	printf("Total empty lines read: %d\n", line_count);
	printf("Expected: Multiple lines each containing just a newline character\n");
}

void test_no_newline_at_end(void)
{
	printf("\n=== TEST 5: File with no newline at end ===\n");
	int fd = open("test_no_newline.txt", O_RDONLY);
	if (fd < 0)
	{
		printf("Error opening test file. Make sure to create it first.\n");
		return;
	}

	char *line;
	int line_count = 0;

	while ((line = get_next_line(fd)) != NULL)
	{
		printf("Line %d: %s", ++line_count, line);
		if (!strchr(line, '\n'))
		{
			printf(" (no newline at end, correct)");
		}
		printf("\n");
		free(line);
	}

	close(fd);
	printf("Expected: Last line should not contain a newline character\n");
}
void test_invalid_fd(void)
{
	printf("\n=== TEST 8: Invalid file descriptor ===\n");
	char *line = get_next_line(-1);

	if (line == NULL)
		printf("Result: NULL (correct for invalid fd)\n");
	else
	{
		printf("Result: \"%s\" (should be NULL for invalid fd)\n", line);
		free(line);
	}

	printf("Expected: NULL\n");
}

void test_directory(void)
{
	printf("\n=== TEST 9: Reading from a directory ===\n");
	int fd = open(".", O_RDONLY);
	if (fd < 0)
	{
		printf("Error opening directory\n");
		return;
	}

	char *line = get_next_line(fd);
	if (line == NULL)
		printf("Result: NULL (correct, can't read directory as text)\n");
	else
	{
		printf("Result: \"%s\" (unexpected: directories should not be readable)\n", line);
		free(line);
	}

	close(fd);
	printf("Expected: NULL or error handling\n");
}

void create_test_files(void)
{
	// Normal file
	int fd = open("test_normal.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd >= 0)
	{
		write(fd, "This is line 1\n", 15);
		write(fd, "This is line 2\n", 15);
		write(fd, "This is line 3\n", 15);
		close(fd);
	}

	// Empty file
	fd = open("test_empty.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd >= 0) close(fd);

	// Long line file
	fd = open("test_long_line.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd >= 0)
	{
		char buffer[10001];
		memset(buffer, 'A', 10000);
		buffer[10000] = '\n';
		write(fd, buffer, 10001);
		close(fd);
	}

	// Newlines only
	fd = open("test_newlines.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd >= 0)
	{
		write(fd, "\n\n\n\n\n", 5);
		close(fd);
	}

	// No newline at end
	fd = open("test_no_newline.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd >= 0)
	{
		write(fd, "Line 1\n", 7);
		write(fd, "Line 2\n", 7);
		write(fd, "Last line with no newline", 25);
		close(fd);
	}
}

void run_tests_with_buffer_size(int buffer_size)
{
	printf("\n===== RUNNING TESTS WITH BUFFER_SIZE = %d =====\n", buffer_size);

	test_normal_file();
	test_empty_file();
	test_long_line();
	test_only_newlines();
	test_no_newline_at_end();
	test_invalid_fd();
	test_directory();
}

int main(void)
{
	printf("===== GET_NEXT_LINE COMPREHENSIVE TEST SUITE =====\n");
	printf("Creating test files...\n");
	create_test_files();

	// You can test different buffer sizes by recompiling with different values
	// Example: cc -D BUFFER_SIZE=1 main.c get_next_line.c get_next_line_utils.c
	printf("\nCurrent BUFFER_SIZE: %d\n", BUFFER_SIZE);

	run_tests_with_buffer_size(BUFFER_SIZE);

	printf("\n===== TEST SUMMARY =====\n");
	printf("1. Normal file: Should read all lines correctly\n");
	printf("2. Empty file: Should return NULL immediately\n");
	printf("3. Long line: Should handle lines longer than BUFFER_SIZE\n");
	printf("4. Only newlines: Should return empty lines with newlines\n");
	printf("5. No newline at end: Last line should be returned without newline\n");
	printf("6. Invalid FD: Should return NULL\n");
	printf("7. Directory: Should handle reading from directories gracefully\n");

	printf("\nFor complete testing, recompile with different BUFFER_SIZE values:\n");
	printf("- BUFFER_SIZE=1 (minimum, tests byte-by-byte reading)\n");
	printf("- BUFFER_SIZE=42 (standard test size)\n");
	printf("- BUFFER_SIZE=10000000 (very large buffer)\n");

	return (0);
}
