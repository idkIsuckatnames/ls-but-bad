#include <stdio.h>
#include <dirent.h>
#include <unistd.h>

int show_all = 0;
int main(int argc, char *argv[]){
  int opt;

  while((opt = getopt(argc, argv, "a")) != -1){
    switch(opt){
      case 'a':
        show_all = 1;
        break;
      default:
        fprintf(stderr, "usage: %s[-a][path]", argv[0]);
        return 1;
    }
  }

  const char *path = (optind < argc) ? argv[optind] : ".";

  DIR *dir = opendir(path);  //I get it, but I do not. FUCK
  if(!dir){
    perror("nuh-uh");  //prints error if someone forgets how to write their directory names
    return 1;
  }
  
  struct dirent *entry;  //it works... somehow. all I know is that it takes this struct from the header file and does magic with it
  while((entry = readdir(dir)) != NULL){
    if(!show_all && entry -> d_name[0] == '.')continue; //removes dotfiles
    printf("%s ", entry ->d_name);   //funny arrow does (*entry).d_name aka making it not point to the address but to the value
    }
  printf("\n"); //do not remove, makes it look pretty
  closedir(dir);
  return 0;
}
