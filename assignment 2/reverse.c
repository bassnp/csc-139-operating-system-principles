/* 
CSC 139-05: 
    Processes HW - program 1
    
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Linked list intreface node that has:
// 1. each text line
// 2. a pointer to the next node (line node)
struct line_node {
    char *text;
    struct line_node *next;
};

// declarations instead of using a header
void print_lines(struct line_node *curr_node, FILE *output);
void free_all_lines(struct line_node *first);

int main(int argc, char *argv[]) {
    //// HANDLE ARGS ////
    // init to terminal i/o for default arg case
    FILE *input = stdin;
    FILE *output = stdout;
    char *input_name = NULL;
    char *output_name = NULL;
    
    // too many arguments
    if (argc > 3) {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }
    
    // get args if exists
    if (argc >= 2) 
        input_name = argv[1];
    if (argc == 3) 
        output_name = argv[2];
    
    //// CHECKS ////

    // check input file exists and valid - (use case 1/2)
    if (input_name != NULL) {
        input = fopen(input_name, "r");
        if (input == NULL) {
            fprintf(stderr, "reverse: cannot open file '%s'\n", input_name);
            exit(1);
        }
    }

    // check output file exists and valid - (use case 2/3)
    if (output_name != NULL) {
        output = fopen(output_name, "w");
        if (output == NULL) {
            fprintf(stderr, "reverse: cannot open file '%s'\n", output_name);
            
            // output file name was valid but content wasn't, tail_node here
            if (input != stdin) 
                fclose(input);

            exit(1);
        }
    }

    // ensure not the same - (use case 3)
    if (input_name != NULL && output_name != NULL) {
        if (strcmp(input_name, output_name) == 0) {
            fprintf(stderr, "Input and output file must differ\n");
            exit(1);
        }
    }
    
    //// REVERSING THE LINES ////

    struct line_node *head_node = NULL;  // points to first line
    struct line_node *tail_node = NULL;  // points to last line
    
    // buffers are annoying, but for line by line ig its nice
    char *line_buffer = NULL;
    size_t line_buffer_length = 0;
    size_t line_length;
    
    while ((line_length = getline(&line_buffer, &line_buffer_length, input)) != -1) {
        // new line nodes from interface
        struct line_node *new_node = malloc(sizeof(struct line_node));
        if (new_node == NULL) {
            fprintf(stderr, "malloc failed\n");
            exit(1);
        }
        
        // set memory for the lines
        new_node->text = malloc(line_length + 1);
        if (new_node->text == NULL) {
            fprintf(stderr, "malloc failed\n");
            exit(1);
        }
        
        // write to the node's text memory we allocated
        strcpy(new_node->text, line_buffer);
        new_node->next = NULL;
        
        // handle the linked list
        if (head_node == NULL) { 
            // init the FIRST node/line
            head_node = new_node;
            tail_node = new_node;
        } else {
            // make last node point to new node
            tail_node->next = new_node;
            tail_node = new_node;
        }
    }
    
    // finally output all lines in reverse order (using recursion!!)
    print_lines(head_node, output);

    //// CLEANUP ////

    // trash
    free(line_buffer);
    free_all_lines(head_node);

    // close if opened
    if (input != stdin) 
        fclose(input);
    if (output != stdout) 
        fclose(output);
    
    return 0;
}

//// HELPERS ////

// output reverse of nodes using depth-first recursion
void print_lines(struct line_node *curr_node, FILE *output) {
    if (curr_node == NULL) 
        return; // too deep
    
    // go deeper
    print_lines(curr_node->next, output);
    
    // recurse back up in reverse order
    fprintf(output, "%s", curr_node->text);
}

// crucially we need to free the line node memory
void free_all_lines(struct line_node *head) {
    struct line_node *curr_node = head;
    
    // traverse nodes and set freee
    while (curr_node != NULL) {
        struct line_node *next_node = curr_node->next;  

        free(curr_node->text); // free array
        free(curr_node);       // free whole struct

        curr_node = next_node; // go next
    }
}
