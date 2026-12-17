#ifndef _MAIN_H
#define _MAIN_H

ssize_t read_textfile(const char *filename, size_t letters);
int create_file(const char *filename, char *text_content);
int append_text_to_file(const char *filename, char *text_content);
void copy_content(int filesrc, int filedes, char *file_from, char *file_to);
void crash_handler(int err_code, char *filename, int fileno);

#endif
