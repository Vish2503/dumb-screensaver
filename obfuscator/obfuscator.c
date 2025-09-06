#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_C_LEXER_IMPLEMENTATION
#include "stb_c_lexer.h"

int main() {
    char *image_file = "DVD_logo_resized.png";

    int original_width = 0;
    int original_height = 0;
    int c = 0;
    unsigned char *original_image = stbi_load(image_file, &original_width, &original_height, &c, 0);

    unsigned char *boolean_image = malloc(original_width * original_height);
    if (boolean_image == NULL) {
        printf("Error: Could not malloc boolean_image\n");
        exit(1);
    }
    memset(boolean_image, 0, sizeof boolean_image);
    int ptr = 0;

    const unsigned char threshold = 0xf0;
    int pixel = 0;
    for (int i = 0; i < 2 * original_height; i += 2) {
        for (int j = 0; j < 2 * original_width; j += 2) {
            boolean_image[ptr++] = (original_image[i * original_width + j + 1] >= threshold);
        }
    }

    free(original_image);

    const char *in = "manual_obfuscate.c";

    FILE *fin = fopen(in, "rb");
    if (fin == NULL) {
        printf("Error: Could not open file %s\n", in);
        exit(1);
    }

    fseek(fin, 0, SEEK_END);
    long fsize = ftell(fin);
    fseek(fin, 0, SEEK_SET);

    char *fin_string = malloc(fsize + 1);
    if (fin == NULL) {
        printf("Error: Could not malloc fin_string\n");
        exit(1);
    }
    fread(fin_string, 1, fsize, fin);

    fclose(fin);

    stb_lexer lexer = {0};
    char store[1024];
    stb_c_lexer_init(&lexer, fin_string, fin_string + fsize, store, 1024);

    for (int i = 0; i < original_height; i++) {
        long prev_token = 0;
        for (int j = 0; j < original_width;) {
            if (boolean_image[i * original_width + j] == 0) {
                printf(" ");
                j += 1;
                long prev_token = 0;
            } else {
                if (stb_c_lexer_get_token(&lexer)) {
                    if (lexer.token == CLEX_dqstring && (*lexer.string & 0b10000000)) { // special case for unicode string
                        int token_size = (lexer.where_lastchar - lexer.where_firstchar + 1);
                        printf("%.*s", token_size, lexer.where_firstchar);
                        j += token_size - 2; // in my case all unicode strings are of size 3, so -2 works.
                    } else {
                        int token_size = (lexer.where_lastchar - lexer.where_firstchar + 1);
                        if ((lexer.token == CLEX_id || lexer.token == CLEX_intlit) && 
                            (prev_token  == CLEX_id || prev_token  == CLEX_intlit)) { // needs a space in between tokens
                            printf(" %.*s", token_size, lexer.where_firstchar);
                            token_size++;
                        } else {
                            printf("%.*s", token_size, lexer.where_firstchar);
                        }

                        j += token_size;
                    }
                    prev_token = lexer.token;
                } else {
                    printf("/"); // fill with comments when no more input file left
                    j += 1;
                }
            }
        }
        printf("\n");
    }

    free(boolean_image);
    free(fin_string);
    return 0;
}