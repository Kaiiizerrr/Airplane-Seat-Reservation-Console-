#include<stdio.h>
#include<stdlib.h>

// constants
#define ROWS 10
#define COLUMNS 4
#define SEATS_COUNT (ROWS * COLUMNS)

// initialize the global variables
char seat[ROWS][COLUMNS]; 
int reserved_seats = 0; 

void intialize_seat(); // initialize the seating arrangement
void print_seat(); // print the seating layout in the terminal and file
void reserve_seat(int row, char col); // reserve seat
void change_seat(int old_row, int new_row, char old_col, char new_col); // change seat
void cancel_seat(int row, char col); // cancel seat
void save_seat(FILE *fp); // save the seat and write it in a file

int main(){
	intialize_seat(); 

    // a new txt file will be generated to keep track of the seat history
	FILE *fp = fopen("reservation.txt", "w");
	if (fp == NULL) {
        printf("Error opening file");
        exit(1);
    }

    // make sure that the program runs until you enter the number 4
	while(1){
	printf("---------------------------------------------------\n");
	print_seat(); 
	printf("---------------------------------------------------");
	printf("\nHello, and welcome to the Seat Reservation Program!\n");
	printf("---------------------------------------------------\n");
	printf("Main Menu:\n");
	printf("1. Reserve a seat\n");
	printf("2. Change your seat\n");
	printf("3. Cancel your seat\n");
	printf("4. End the program\n");
	printf("---------------------------------------------------\n");
	printf("Please select the number of action you want to take: ");
	int choice;
	scanf("%d", &choice);	
	switch(choice) {
		case 1: // calls the reserve seat function
			int row; 
			char col; 
			printf("Enter row (1-10) and column (A-D): "); 
			scanf("%d%c", &row, &col); 
			reserve_seat(row, col); 
			save_seat(fp); 
			break; 
		case 2:  // calls the change seat function
		    int old_row, new_row; 
		    char old_col, new_col;
		    
		    printf("Enter old row (1-10) and old column (A-D): "); 
		    scanf("%d%c", &old_row, &old_col);
		    printf("Enter new row (1-10) and new column (A-D): "); 
		    scanf("%d%c", &new_row, &new_col);
		    
		    change_seat(old_row, new_row, old_col, new_col); 
		    save_seat(fp); 
		    break; 
		case 3: // calls the cancel seat function
		    int cancel_row; 
		    char cancel_col; 
		    
		    printf("Enter the row (1-10) and column (A-D) of the seat you want to cancel: "); 
			scanf("%d%c", &cancel_row, &cancel_col); 
		    
		    cancel_seat(cancel_row, cancel_col); 
		    save_seat(fp); 
			break; 	
		case 4: 
	        exit(0); // terminates the program
		    break;
	default:
		printf("Invalid, please try again!\n");
}
    if (reserved_seats == SEATS_COUNT){ // if the airplane seats are full
    	printf("Full\n\n");
		save_seat(fp);  
    	return 0;
	}
	
}   

    fclose(fp); // close the file
	return 0;
}

void intialize_seat(){
	for (int i=0; i<ROWS; i++){
		for (int j=0; j<COLUMNS; j++){
			seat[i][j]=j+'A'; // initializes the seats and their seat letter
		}
	}
	
}

void print_seat(){
    // prints the seat using double for loop (runs in rows and columns)
	for (int i=0; i<ROWS; i++){
		printf("%d ", i+1);
		for (int j=0; j<COLUMNS; j++){
			printf("%c ", seat[i][j]); 
		}
		printf("\n");
	}
	
}

void change_seat(int old_row, int new_row, char old_col, char new_col){
	if (seat[old_row-1][old_col-'A'] != 'X'){
		printf("This seat is not reserved, so it cannot be changed\n\n"); // check if the seat is not reserved (cannot be changed if not reserved) 
		return; 
	}
	if (seat[new_row-1][new_col-'A'] == 'X'){
		printf("The seat is already reserved, try again\n\n"); // check if the newly wanted seat is already reserved (cannot be changed if the seat is reserved)
		return; 
	}

    // change the seats
	seat[old_row-1][old_col-'A'] = old_col; 
	seat[new_row-1][new_col-'A'] = 'X'; 
    
    printf("Change Success!\n\n"); 
	
}

void cancel_seat(int row, char col){
	if (seat[row-1][col-'A'] != 'X'){
		printf("The seat is not reserved, please try again!\n\n"); // check if the seat is reserved (cannot cancel if the seat is not reserved)
		return; 
	}

    // cancel the seat
	seat[row-1][col-'A'] = col; 
	printf("Cancel Success!\n\n");
	reserved_seats--;
}

void save_seat(FILE *fp) {
    // print the seats in the file
	fprintf(fp, "\nProgram History\nNote that seats that are marked by 'X' are reserved\n\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            fprintf(fp, "%c ", seat[i][j]);
        }
        fprintf(fp, "\n");
        fflush(fp); 
    }
    printf("Saved to the file Successfully!\n\n"); 
}

void reserve_seat(int row, char col){
	if (seat[row-1][col-'A'] == 'X'){
		printf("The seat is already reserved!\n\n");  // check if the seat is already reserved (cannot reserve an occupied seat)
		return; 
	}
	seat[row-1][col-'A'] = 'X'; 
	reserved_seats++; 
	printf("Reservation Success!\n\n"); 
}
