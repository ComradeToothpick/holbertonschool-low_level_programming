#include <stddef.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include "main.h"

/**
 * read_textfile - Reads the textfile @filename and prints it to stdout
 * @filename: The name of the file to open
 * @letters: The number of letters to read and print
 * Return: The number of letters actually read and printed, or 0 on fail
 */
ssize_t read_textfile(const char *filename, size_t letters)
{
	ssize_t file_read_count, write_count;
	int filedes;
	char *buffer;

	buffer = malloc(sizeof(char) * letters);
	if (buffer == NULL)
		return (0);

	filedes = open(filename, O_RDONLY);
	if (filedes == -1)
	{
		free(buffer);
		return (0);
	}
	file_read_count = read(filedes, buffer, letters);
	if (close(filedes) != 0)
	{
		free(buffer);
		return (0);
	}
	write_count = write(STDOUT_FILENO, buffer, file_read_count);
	free(buffer);
	if (write_count == -1 || write_count != file_read_count)
		return (0);
	return (write_count);
}
