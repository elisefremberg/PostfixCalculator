//HW9-Postfix Calculator
//Computing ID: kae6ja@virginia.edu
//Sources: https://www.geeksforgeeks.org/c/dynamic-memory-allocation-in-c-using-malloc-calloc-free-and-realloc/ <-- used for malloc calling and how to check if it worked
//https://stackoverflow.com/questions/3764014/how-do-you-read-scanf-until-eof-in-c <-- used for help on how to read whitespace-seperated tokens until the input ends with scanf

//include statements
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

//IMPLEMENTING A SINGLE LINKED LIST STACK
//struct for the nodes we will use in the singly linked list stack: have the int value and the next value its pointing to
typedef struct node{
	//stores the int value in this node
	int value;
	//pointer to the next node
	struct node *next;
} node;

//push function
void push (node **head, int value){
	//allocate memory for a new node from heap
	node *new_node = malloc(sizeof(node));

	//check if the malloc worked
	if (new_node == NULL){
		printf("Malloc failed.");
		return;
	}

	//store the given value in the new node
	new_node->value = value;
	//the next node for new_node is the current head
	new_node->next = *head;
	//update top so that it now points to new_node
	*head = new_node;
}

//pop function
int pop(node **head){
	//store the current top of the stack in a temp node
	node *temp = *head;
	//save the value
	int value = temp->value;

	//move the head pointer to the node we are popping's next node (removes the top node from the stack)
	*head = temp->next;

	//FREE THE MALLOCED DATA
	free(temp);

	//return the value that was removed
	return value;
}

//print the stack with top/head shown first (on the left)
void print_stack(node *head){
	//always print the opening bracket
	printf("[ ");

	//keep iterating through the stack until we reach the end
	while (head != NULL){
		//print the current node's value
		printf("%d", head->value);

		//if this is not the last node, then print a comma and a space
		if (head->next != NULL){
			printf(", ");
		}

		//move to next node
		head = head->next;
	}

	//after iterating through whole stack, always print a closing bracket and new line
	printf(" ]\n");
}

//free ALL memory we malloced for the stack
void free_stack(node *head){
	//temp pointer to temporarily hold the nodes we are going to free
	node *temp;

	//iterate through until stack in empty
	while (head != NULL){
		//save current head node temp
		temp = head;
		//move head to point to the next node
		head = head->next;
		//free the old node in temp
		free(temp);
	}
}

//helper function: returns 1 if the stack has atleast 2 elements --> otherwise return 0
int has_two_values(node *head){
	return (head != NULL && head->next != NULL); 
}


//main function: where the program will start
int main (void){
	//create an empty stack 
	node *stack = NULL;
	//create an array to store each input token as a string
	char token[100];

	//read one token at a time until input ends (help from stackoverflow source i cited)
	while (scanf("%99s", token) == 1){
		//check for valid operators (+,-,*,p)
		if (strcmp(token, "+") == 0 || strcmp(token, "-") == 0 || strcmp(token, "*") == 0 || strcmp(token, "p") == 0){
				//make suer there are at least two values in the stack, else break
				if (!has_two_values(stack)){
					break;
				}

				//pop the top/head value as right value in the oepration
				int right = pop(&stack);
				//pop the next value as the left value in the operation
				int left = pop(&stack);

				//hv a variable to store the result
				int result;

				//now based on what the token is, do the correct operation on the two values we just popped
				if (strcmp(token, "+") == 0){
					result = left + right;
				}
				else if (strcmp(token, "-") == 0){
					result = left - right;
				}
				else if (strcmp(token, "*") == 0){
					result = left * right;
				}
				else{ //if it made it this far, the token must be p
					//multiply the left number by itself by the right number of times
					result = 1;
					for (int i = 0; i < right; i++){
						result = result * left;
					}
				}

				//push the result back onto the stack
				push (&stack, result);
		}
		else{

			//now if its not one of the operators, check if its a number
			//a pointer that will point to where the number conversion stopped
			char *end;

			//try to turn the string token into a number in base 10
			//end will point to where it stopped reading
			long num = strtol(token, &end, 10);

			//check to see if we reached the end of the string
			if (*end == '\0'){
				//if we did, then the whole token was a valid number, so push that onto the stack
				push(&stack, (int) num);
			}
			//otherwise, break if it wasnt a valid int
			else{
				break;
			}
		}
	}

	//print the remianing values on the stack
	print_stack(stack);
	//free all the memory we malloced when building the stack
	free_stack(stack);



	return 0;
}
