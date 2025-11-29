// C program to demonstrate two-way communication between parent and child processes using pipes
// P1 (parent): Accepts first input, sends to P2, reads result, appends "gobison.org", prints final output
// P2 (child):  Receives input, appends "howard.edu", requests second input, appends it, sends back to P1

#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<string.h>
#include<sys/wait.h>

#define MAX_BUFFER 100

int main()
{
	// Create two pipes for bidirectional communication
	int parent_to_child[2];   // Pipe for parent to child communication
	int child_to_parent[2];   // Pipe for child to parent communication

	// Strings for concatenation
	char first_domain[] = "howard.edu";
	char final_domain[] = "gobison.org";
	char first_input[MAX_BUFFER];
	char second_input[MAX_BUFFER];
	pid_t child_pid;

	// Create first pipe (parent -> child)
	if (pipe(parent_to_child) == -1)
	{
		fprintf(stderr, "Error: Failed to create first pipe\n");
		return 1;
	}

	// Create second pipe (child -> parent)
	if (pipe(child_to_parent) == -1)
	{
		fprintf(stderr, "Error: Failed to create second pipe\n");
		return 1;
	}

	// Prompt user for first input in parent process
	printf("Input : ");
	if (scanf("%99s", first_input) <= 0)
	{
		fprintf(stderr, "Error: Failed to read input\n");
		return 1;
	}

	// Create child process
	child_pid = fork();

	if (child_pid < 0)
	{
		fprintf(stderr, "Error: Fork failed\n");
		return 1;
	}

	// PARENT PROCESS (P1)
	else if (child_pid > 0)
	{
		// Close unused ends of pipes in parent
		close(parent_to_child[0]);  // Close read end of parent->child pipe
		close(child_to_parent[1]);  // Close write end of child->parent pipe

		// Send first input to child through parent_to_child pipe
		if (write(parent_to_child[1], first_input, strlen(first_input) + 1) < 0)
		{
			fprintf(stderr, "Error: Write to pipe failed\n");
			return 1;
		}

		// Wait for child to complete processing
		wait(NULL);

		// Read the processed string from child
		char final_result[MAX_BUFFER];
		if (read(child_to_parent[0], final_result, MAX_BUFFER) < 0)
		{
			fprintf(stderr, "Error: Read from pipe failed\n");
			return 1;
		}

		// Append final domain to complete the URL
		strcat(final_result, final_domain);

		// Print the complete output only from parent
		printf("Output : %s\n", final_result);

		// Close remaining pipe ends
		close(parent_to_child[1]);
		close(child_to_parent[0]);
	}

	// CHILD PROCESS (P2)
	else
	{
		// Close unused ends of pipes in child
		close(parent_to_child[1]);  // Close write end of parent->child pipe
		close(child_to_parent[0]);  // Close read end of child->parent pipe

		// Read the first input from parent
		char processed_string[MAX_BUFFER];
		if (read(parent_to_child[0], processed_string, MAX_BUFFER) < 0)
		{
			fprintf(stderr, "Error: Read from pipe failed\n");
			exit(1);
		}

		// Append the first domain to the input string
    
		strcat(processed_string, first_domain);
		printf("Output : %s\n", processed_string);

		// Request second input from user in child process
		printf("Input : ");
		if (scanf("%99s", second_input) <= 0)
		{
			fprintf(stderr, "Error: Failed to read input\n");
			exit(1);
		}

		// Append second input to the processed string
		strcat(processed_string, second_input);

		// Send the final processed string back to parent
		if (write(child_to_parent[1], processed_string, strlen(processed_string) + 1) < 0)
		{
			fprintf(stderr, "Error: Write to pipe failed\n");
			return 1;
		}

		// Close remaining pipe ends
		close(parent_to_child[0]);
		close(child_to_parent[1]);

		exit(0);
	}

	return 0;
}
