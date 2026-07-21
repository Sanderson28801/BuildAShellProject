#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

/* TODO (tokenize): implement per the lesson description. */

int main(void) {
    char line[1024];
    // char token[1024];
    char tokens[1024][1024];
    int token_count = 0;
    int token_id = 0;
    bool in_single_quote = false;
    bool in_double_quote = false;
    

    while (fgets(line, sizeof line, stdin)) {
        if (line[0] == '\n' || line[0] == 0) continue;
        size_t line_length = strlen(line);

        for (size_t i = 0; i < line_length; ++i){
            switch (line[i]) {
                case ' ':
                    
                    if (in_single_quote || in_double_quote){
                        // printf("Skipping space\n");
                        tokens[token_count][token_id] = line[i];
                        ++token_id;
                        
                    }
                    else {
                        ++token_count;
                        // tokens[token_count][0] = '\0'; 
                        token_id = 0;
                    }
                    break;
                case '\'':
                    in_single_quote = !in_single_quote;
                    // printf("single quote\n");
                    break;
                case '"':
                    in_double_quote = !in_double_quote;
                    // printf("double quote\n");
                    break;
                case '\\':
                    i++;
                    if (i < line_length){
                        tokens[token_count][token_id] = line[i];
                        ++token_id;
                    }
                    break;
                case '>':
                case '<':
                case '|':
                    token_count++;
                    token_id = 0;
                    tokens[token_count][token_id] = line[i];
                    token_count++;
                    break;
                default:
                    tokens[token_count][token_id] = line[i];
                    ++token_id;
            }
        }
        if(in_single_quote || in_double_quote){
            printf("ERR unterminated quote\n");
            token_count = 0;
            break;
        }
        
        ++token_count;
        token_id = 0;
        
        
    }
    // printf("After err %lu\n", token_count);
    for (int i = 0; i < token_count - 1; ++i){
        printf("[%s] ", tokens[i]);
    }
    if(token_count > 0){
        printf("[%s]", tokens[token_count - 1]);
    }

    return 0;
}
