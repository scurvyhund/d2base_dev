#include <stdio.h>
#include <stdlib.h>

void convertToMarkup(const char *inputFile, const char *outputFile) {
    FILE *in = fopen(inputFile, "r");
    FILE *out = fopen(outputFile, "w");
    char line[256];

    if (in == NULL || out == NULL) {
        perror("Error opening file");
        return;
    }

    while (fgets(line, sizeof(line), in)) {
        // Example: Convert lines starting with '#' to HTML headings
        if (line[0] == '#') {
            fprintf(out, "<h1>%s</h1>\n", line + 1); // Skip '#'
        } else {
            fprintf(out, "<p>%s</p>\n", line);
        }
    }

    fclose(in);
    fclose(out);
}

int main() {
    convertToMarkup("README.txt", "output.md");
    return 0;
}

