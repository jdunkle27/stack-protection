#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/mman.h>
#include<unistd.h>
#include <limits.h>
#include <signal.h>
#include <malloc.h>
#include<string.h>

#define handle_error(msg) do {perror(msg); exit(EXIT_FAILURE);} while(0)

static char *buffer;

/* 
Note: calling printf() from a signal handler is not safe
(and should not be done in production programs), since
printf() is not async-signal-safe; see signal-safety(7).
Nevertheless, we use printf() here as a simple way of
showing that the handler was called. 
*/
static void handler(int sig, siginfo_t *si, void *unused){
  printf("Got SIGSEGV at address: 0x%lx\n", (long) si->si_addr);
  exit(EXIT_FAILURE);
}
  
int main(int argc, char *argv[]){
  char *p, *buffer; // * means 'a pointer to'
	char c; //c is a char
  int pagesize;
	int i = 0, size;
  
  struct sigaction sa;
  sa.sa_flags = SA_SIGINFO;
  sigemptyset(&sa.sa_mask);
  sa.sa_sigaction = handler;
  
  if(sigaction(SIGSEGV, &sa, NULL) == -1)
    handle_error("sigaction");

  // Initializing Pagesize, most systems its 4096 bytes
  pagesize = sysconf(_SC_PAGE_SIZE);
  
  if(pagesize == -1)
    handle_error("sysconf");
 
  //Allocate a buffer; it will have the default protection of PROT_READ|PROT_WRITE. 
  size = pagesize * 10;
  p = memalign(pagesize, size); //Allocating buffer of size of ten pages
  
  if (p == NULL)
    handle_error("memalign");

  memset(p, 0x00, size); // Zeros
  memset(p, 0x41, size); // 'A'
  
  for(i = 0; i < 10; i++){
    /*
    Printing all pages first bytes from first page. 
    The usage of %d format specifier causes compilation warnings.
    */	
	  printf("Address of %d Page: %lx\n", i + 1 , p + (i * pagesize));	
  }

  // TODO: Start writing code here and can define variables for functions above
  //call it 'buffer' now
  buffer = p;
  i = 0;


  
  *(buffer + (pagesize * 8) + 0) = 'J';
  *(buffer + (pagesize * 8) + 1) = 'O';
  *(buffer + (pagesize * 8) + 2) = 'N';
  *(buffer + (pagesize * 8) + 3) = 'N';
  *(buffer + (pagesize * 8) + 4) = 'Y';


  *(buffer + (pagesize * 9) + 0) = 'J';
  *(buffer + (pagesize * 9) + 1) = 'O';
  *(buffer + (pagesize * 9) + 2) = 'N';
  *(buffer + (pagesize * 9) + 3) = 'N';
  *(buffer + (pagesize * 9) + 4) = 'Y';

  printf("Page 9 with first name:\n");
  for (i = 0; i < 5; i++){
    printf("%d=%c, %lx\n", i + 1, *(buffer + (pagesize * 8) + i), (buffer + (pagesize * 8) + i)); 
  }
  printf("Page 10 with first name:\n");
  for (i = 0; i < 5; i++){
    printf("%d=%c, %lx\n", i + 1, *(buffer + (pagesize * 9) + i), (buffer + (pagesize * 9) + i)); 
  }

  //multiply the size since pages 7 and 8 are right next to each other
  if (mprotect(buffer +  (pagesize *6), pagesize *2, PROT_READ | PROT_WRITE) == -1){
    handle_error("mprotect");
  }

  *(buffer + (pagesize * 6) + 0) = 'D';
  *(buffer + (pagesize * 6) + 1) = 'U';
  *(buffer + (pagesize * 6) + 2) = 'N';
  *(buffer + (pagesize * 6) + 3) = 'K';
  *(buffer + (pagesize * 6) + 4) = 'L';
  *(buffer + (pagesize * 6) + 5) = 'E';

  *(buffer + (pagesize * 7) + 0) = 'D';
  *(buffer + (pagesize * 7) + 1) = 'U';
  *(buffer + (pagesize * 7) + 2) = 'N';
  *(buffer + (pagesize * 7) + 3) = 'K';
  *(buffer + (pagesize * 7) + 4) = 'L';
  *(buffer + (pagesize * 7) + 5) = 'E';

  printf("Page 7 with last name:\n");
  for (i = 0; i < 6; i++){
    printf("%d=%c, %lx\n", i + 1, *(buffer + (pagesize * 6) + i), (buffer + (pagesize * 6) + i)); 
  }
  printf("Page 8 with last name:\n");
  for (i = 0; i < 6; i++){
    printf("%d=%c, %lx\n", i + 1, *(buffer + (pagesize * 7) + i), (buffer + (pagesize * 7) + i)); 
  }


  //multiply the size since pages 5 and 6 are right next to each other
  if (mprotect(buffer + (pagesize *4), pagesize *2, PROT_WRITE) == -1){
    handle_error("mprotect");
  }
  *(buffer + (pagesize * 4) + 0) = 'j';
  *(buffer + (pagesize * 4) + 1) = 'w';
  *(buffer + (pagesize * 4) + 2) = 'd';
  *(buffer + (pagesize * 4) + 3) = '1';
  *(buffer + (pagesize * 4) + 4) = '5';


  *(buffer + (pagesize * 5) + 0) = 'j';
  *(buffer + (pagesize * 5) + 1) = 'w';
  *(buffer + (pagesize * 5) + 2) = 'd';
  *(buffer + (pagesize * 5) + 3) = '1';
  *(buffer + (pagesize * 5) + 4) = '5';

  printf("Page 5 with username:\n");
  for (i = 0; i < 5; i++){
    printf("%d=%c, %lx\n", i + 1, *(buffer + (pagesize * 4) + i), (buffer + (pagesize * 4) + i)); 
  }

  printf("Page 6 with username:\n");
  for (i = 0; i < 5; i++){
    printf("%d=%c, %lx\n", i + 1, *(buffer + (pagesize * 5) + i), (buffer + (pagesize * 5) + i)); 
  }

  int copy_size = pagesize * 2;
  char *copy_buffer = calloc(pagesize, size);

  memcpy(copy_buffer, buffer + (pagesize * 6), copy_size);

  printf("Copied Page 7:\n");
  for (i = 0; i < 6; i++) {
      printf("%d=%c, %lx\n", i + 1, *(copy_buffer + i), (copy_buffer + i));
  }
  
  printf("Copied Page 8:\n");
  for (i = 0; i < 6; i++) {
      printf("%d=%c, %lx\n", i + 1, *(copy_buffer + pagesize + i), (copy_buffer + pagesize + i));
  }
  
  copy_size = pagesize;
  memcpy(copy_buffer, buffer + (pagesize * 5), copy_size);
  memcpy(copy_buffer + pagesize, buffer + (pagesize * 5), copy_size);

  printf("Copied Page 6:\n");
  for (i = 0; i < 5; i++) {
      printf("%d=%c, %lx\n", i + 1, *(copy_buffer + i), (copy_buffer + i));
  }
  
  printf("Copied Page 9:\n");
  for (i = 0; i < 5; i++) {
      printf("%d=%c, %lx\n", i + 1, *(copy_buffer + pagesize + i), (copy_buffer + pagesize + i));
  }

  exit(EXIT_SUCCESS);
}
