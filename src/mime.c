#include "../include/mime.h"

#include <string.h>

const char *get_mime_type(const char *path){
  const char *ext = strrchr(path, '.');

  if(ext == NULL){
    return "application/octet-stream";
  }

  if(strcmp(ext, ".html") == 0){
    return "text/html";
  }

  if(strcmp(ext, ".css")){
    return "text/css";
  }

  if(strcmp(ext, ".js")){
    return "application/javascript";
  }

  if(strcmp(ext, ".png")){
    return "image/png";
  }

  if(strcmp(ext, ".jpg")){
    return "image/jpeg";
  }

  return "application/octet-stream";
}
