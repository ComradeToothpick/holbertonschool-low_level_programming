#include <fcntl.h>
#include <unistd.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include "main.h"

/**
 * main - Entry point
 * @ac: The number of arguments passed
 * @av: Array of each argument passed
 * Return: 0 on success, exit on fail
 */
int main(int ac, char *av[])
{
	mode_t perms;
	int filesrc, filedes;
	char *file_from, *file_to;

	if (ac != 3)
		crash_handler(97, NULL, 0);
	file_from = av[1];
	file_to = av[2];
	filesrc = open(file_from, O_RDONLY);
	if (filesrc == -1)
		crash_handler(98, file_from, 0);
	perms = S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH;
	filedes = open(file_to, O_WRONLY | O_CREAT | O_TRUNC, perms);
	if (filedes == -1)
		crash_handler(99, file_to, 0);
	copy_content(filesrc, filedes, file_from, file_to);
	if (close(filesrc) == -1)
		crash_handler(100, NULL, filesrc);
	if (close(filedes) == -1)
		crash_handler(100, NULL, filedes);
	return (0);
}

/**
 * copy_content - Copies the content from @filesrc to @filedes using write
 * @filesrc: The file descriptor of the source file
 * @filedes: The file descriptor of the destination file
 * @file_from: The name of the file to copy from
 * @file_to: The name of the file to copy to
 */
void copy_content(int filesrc, int filedes, char *file_from, char *file_to)
{
	char *buffer[1024];
	int reading;
	ssize_t read_count, write_count;

	read_count = 0;
	write_count = 0;
	reading = 1;
	while (reading)
	{
		read_count = read(filesrc, buffer, 1024);
		if (read_count < 1024)
			reading = 0;
		if (read_count == -1)
			crash_handler(98, file_from, 0);
		write_count = write(filedes, buffer, read_count);
		if (write_count == -1)
			crash_handler(99, file_to, 0);
	}
}

/**
 * crash_handler - handles crashes
 * @err_code: The exit code, used to determin what to print to stderr
 * @filename: The file name to print for case 98 or 99
 * @fileno: The file number to print for case 100
 */
void crash_handler(int err_code, char *filename, int fileno)
{
	switch (err_code)
	{
	case 97:
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		break;
	case 98:
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", filename);
		break;
	case 99:
		dprintf(STDERR_FILENO, "Error: Can't write to %s\n", filename);
		break;
	case 100:
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fileno);
		break;
	}
	exit(err_code);
}
