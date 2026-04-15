#define MAX_SIZE 30 // maximum bytes for command buffer (<=30 chars total)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char who[12]; //username buffer (this means it assumes input <=11 chars + null.)
int size = MAX_SIZE; //passed to show_notes and assume unsigned int fits.
char password[12]; // passw buffer 

void show_notes(unsigned int size) // display notes file for given person
 { 

    char person[12]; // local buffer for one person, fixed chars to 12 
    char command[size]; // buffer sized by param which is 30 bytes

    printf("Whose notes: ");
    scanf("%11s", person); // safe 12 byte buffer now (11 chars and a null terminator)

    strcpy (command, "cat notes/"); // copy 9 chars including null
    strcat (command, person); // append person with no length check vs size
    system (command); // execute shell command 



}


// auth check in main is extremely flawed
//gets who/pass via unsafe scanf
// there is a logic bug: always call show_notes except exact "ian/iscool".
int main() {

    printf("Username: ");
    scanf("%s", who); //unsafe: no limit on who
    printf("Password: ");
    scanf("%s", password); //unsafe: no limit on passw.


    if ((strcmp(who, "ian") == 0) && (strcmp(password, "iscool") == 0))
       show_notes(size);

    else {
        if ((strcmp(who, "george") == 0) && (strcmp(password, "iscooler") == 0))
            show_notes(size); // georrge + wrong pass leads to showing notes
        else 
            exit(0);
    }
    
    return 0;
}
