#define MAX_SIZE 30 // maximum bytes for command buffer (<=30 chars total)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char who[12]; //username buffer (this means it assumes input <=11 chars + null.)
int size = MAX_SIZE; //passed to show_notes and assume unsigned int fits.
char password[12]; // passw buffer 

void show_notes(unsigned int size) // display notes file for given person
 { 
    char person[12]; // local buffer for username input, 11 chars+NULL
    char command[size]; // shell command buffer, max 30 bytes 

    printf("Whose notes: ");
    scanf("%11s", person); // FIX #2 safe 12 byte buffer now (11 chars and a null terminator)

    strcpy (command, "cat notes/"); // copy 10 chars including null
    strcat (command, person); // append person with no length check vs size #UNFIXED!
    system (command); // execute shell command, displays note files 



}

//ADDED THIS SECTION AS A FIX FOR VULN 4 (FIX #3)
int check_credentials (char *username, char *password){
FILE *file; // file pointer = credentials.txt
char *stored_user; //pointer to username (parse from line)
char *stored_password; //pointer to pass (parse from line)
char line[30]; // buffer to store each line from the file

file = fopen("credentials.txt", "r"); //open file.txt in read mode!

if (file==NULL) //check if file exists, if it doesn't dny access
return 0;


while (fgets(line, sizeof(line), file)){ //reading lines 
  stored_user = strtok(line, ":"); //split on colon to get username
  stored_password = strtok(NULL, "\n"); //get pass after colon

  if (stored_user != NULL && stored_password != NULL);{
    if (strcmp(username, stored_password)== 0 && strcmp(password, stored_password)== 0){
      fclose(file); //close file before returning 
      return 1; //credential match successfull = grant access
    }
  
  fclose(file);
return 1;
  }
}
fclose(file);
return 0; //no match ? --> return fail
}

// auth check in main is extremely flawed
//gets who/pass via unsafe scanf
// there is a logic bug: always call show_notes except exact "ian/iscool".
int main() {

    printf("Username: ");
    scanf("%11s", who); //FIX #2 width limitation preventing buffer overflow
    printf("Password: ");
    scanf("%11s", password); //FIX #2


//FIX #1 only call show_notes if credentials are correct 
//FIX #3 use check_credentials() instead of built in comparison 
if (check_credentials(who, password))
    show_notes(size); //corret credentials --> display notes
  else
  exit(0); //invalid credentials --> exit 
    return 0;
}
