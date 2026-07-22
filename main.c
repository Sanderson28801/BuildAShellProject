#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

int main(void) {
    char line[1024];
    char tokens[1024][1024];
    int token_count = 0;
    int token_id = 0;
    bool in_single_quote = false;
    bool in_double_quote = false;
    int chars_preceding = 0;

    while (fgets(line, sizeof line, stdin)) {
        if (line[0] == '\n' || line[0] == 0) continue;
        size_t line_length = strlen(line);

        for (size_t i = 0; i < line_length; ++i){
            switch (line[i]) {
                case ' ':    
                    if (in_single_quote || in_double_quote){
                        
                        tokens[token_count][token_id] = line[i];
                        tokens[token_count][++token_id] = '\0';
                        
                    }
                    else if (chars_preceding > 0 | strlen(tokens[token_count]) > 0){
                        ++token_count;
                        token_id = 0;
                        chars_preceding = 0;
                    }
                    break;
                case '\'':
                    in_single_quote = !in_single_quote;
                    ++chars_preceding;
                    break;
                case '"':
                    in_double_quote = !in_double_quote;
                    ++chars_preceding;
                    break;
                case '\\':
                    i++;
                    if (i < line_length){
                        tokens[token_count][token_id] = line[i];
                        tokens[token_count][++token_id] = '\0';
                    }
                    break;
                case '>':
                case '<':
                case '|':
                    
                    if (strlen(tokens[token_count]) > 0 || chars_preceding > 0){
                        token_count++;
                        token_id = 0;
                        chars_preceding = 0;
                    }
                    tokens[token_count][token_id] = line[i];
                    token_count++;
                    break;
                default:
                    
                    tokens[token_count][token_id] = line[i];
                    tokens[token_count][++token_id] = '\0';
            }
        }
        if(in_single_quote || in_double_quote){
            printf("ERR unterminated quote\n");
            token_count = 0;
            chars_preceding = 0;
            break;
        }
        
        ++token_count;
        token_id = 0;
        
        
    }
    if (strlen(tokens[token_count - 1]) == 0){
        token_count--;
    }



    bool pipe_err = false;
    for (int i = 0; i < token_count; ++i){
        if (tokens[i][0] == '|'){
            if (i - 1 < 0){
                pipe_err = true;
            } else if (i + 1 >= token_count){
                pipe_err = true;
            } else if (strlen(tokens[i - 1]) == 0 || strlen(tokens[i+1]) == 0 || tokens[i - 1][0] == '|' || tokens[i + 1][0] == '|'){
                pipe_err = true;
            }
        }
    }
    if (pipe_err){
        printf("ERR syntax error: empty command in pipeline");
        return 1;
    }



    
    for (int i = 0; i < token_count - 1; ++i){
        printf("%s ", tokens[i]);
    }
    if(token_count > 0){
        printf("%s", tokens[token_count - 1]);
    }
    

    return 0;
}


char **gettokens(char **token_buffer, char *line, bool *unterminated){

}
