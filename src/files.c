#include "../include/files.h"

#include <stdio.h>
#include <stdlib.h>

char *read_file(const char *path, size_t *file_size){
  FILE *file = fopen(path, "rb");

  if(file == NULL){
    return NULL;
  }

  if(fseek(file, 0, SEEK_END) != 0){
    fclose(file);
    return NULL;
  }

  long size = ftell(file);

  if(size < 0){
    fclose(file);
    return NULL;
  }

  rewind(file);

  char *buffer = malloc(size + 1);

  if(buffer == NULL){
    fclose(file);
    return NULL;
  }

  size_t bytes_read = fread(buffer, 1, size, file);

  if(bytes_read != (size_t)size){
    free(buffer);
    fclose(file);

    return NULL;
  }
  
  buffer[size] = '\0';
  fclose(file);
  *file_size = size;

  return buffer;
}
