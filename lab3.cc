/*
Program: lab3.cc
Name: Apollo Pierce

Description:
This program creates a shared memory segment and then prints its information and uses it to send a message from a child process to its parent.
*/

#include <stdio.h>
#include <unistd.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
int main(int argc, char *argv[]) {
  int segment_id; // identifier of the shared memory segment
  unsigned short mode; // permissions of the segment
  struct shmid_ds shmbuffer; // the shared memory segment
 
  // Step 1: Create a new shared memory segment using shmget
  segment_id = shmget(IPC_PRIVATE, 400, S_IRUSR | S_IWUSR);
  printf("New shared memory segment is created: %d\n", segment_id);
  ////

  // Step 2: Retrieve the information of the segment
  if (shmctl(segment_id, IPC_STAT, &shmbuffer) == -1) {
      printf("Unable to access segment %d\n",segment_id);
      return 0;
  }

  // Step 3: output information about the segment in the required format
  ////
//printing the table header
  printf("%-10s%-8s%-12s%-8s%-8s%s\n", "ID", "KEY", "MODE", "OWNER", "SIZE", "ATTACHES");
  printf("%-10s%-8s%-12s%-8s%-8s%s\n", "--", "---", "----", "-----", "----", "--------");

//pringint segment ID
  printf("%-10d", segment_id);

//printing the key. it needs to be _key on macOS and __key on linux
#ifdef __APPLE__
  printf("%-8d", (int) shmbuffer.shm_perm._key);
#else
  printf("%-8d", (int) shmbuffer.shm_perm.__key);
#endif


  // Output mode in the right format
  mode = shmbuffer.shm_perm.mode;

  /** OWNER */
  if (mode & 0400)
      printf("r");
  else
      printf("-");
  if (mode & 0200)
      printf("w");
  else
      printf("-");
  if (mode & 0100)
      printf("a");
  else
      printf("-");

  /** GROUP */
  if (mode & 0040)
      printf("r");
  else
      printf("-");
  if (mode & 0020)
      printf("w");
  else
      printf("-");
  if (mode & 0010)
      printf("a");
  else
      printf("-");
     
  /** WORLD */
  if (mode & 0004)
      printf("r");
  else
      printf("-");
  if (mode & 0002)
      printf("w");
  else
      printf("-");
  if (mode & 0001)
      printf("a");
  else
      printf("-");

  //printing the owner UID, size, and number of attaches after the mode
  printf("   %-8d%-8lu%d\n\n",
         (int) shmbuffer.shm_perm.uid,
         (unsigned long) shmbuffer.shm_segsz,
         (int) shmbuffer.shm_nattch);

  // ...
  // Step 4: Create a new process using fork
  ////
//create the child process
  pid_t pid = fork();
  ////

  // Step 5: The child process sends a message to the parent process via the shared memory segment created in Step 1 and the parent prints out the message it received from the child process
  ////
//the child (pid 0) sends the message and the parent receives it
  if (pid == 0){

//child attaches the segment, writes the message into it, then detaches
      char *shared_memory = (char *) shmat(segment_id, NULL, 0);

      snprintf(shared_memory, 400, "Hello parent process!");
      shmdt(shared_memory);

      return 0;
  }else {
//parent waits for the child to write the message
      wait(NULL);
      char *shared_memory = (char *) shmat(segment_id, NULL, 0);

      printf("Parent received message from Child: %s\n", shared_memory);
      shmdt(shared_memory);
  }
  ////
}