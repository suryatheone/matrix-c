#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../include/matrix.h"

#define MAX_MATRICES 26
#define INPUT_BUFFER_SIZE 256

// Struct to associate a name with a matrix
typedef struct {
    char name;
    Matrix* matrix;
} NamedMatrix;

// Storage for named matrices
static NamedMatrix named_matrices[MAX_MATRICES];
static int matrix_count = 0;

// --- Forward Declarations ---
void initializeStorage();
void cleanupStorage();
void printHelp();
void printMatrixNicely(const char* name, const Matrix* matrix);
NamedMatrix* findNamedMatrix(char name);
void addOrUpdateMatrix(char name, Matrix* matrix);
void handleCreateCommand(char* args);
void handleIdentityCommand(char* args);
void handlePrintCommand(char* args);
void handleListCommand();
void handleBinaryOpCommand(char* args, Matrix* (*op)(Matrix*, Matrix*));
void handleTransposeCommand(char* args);
void handleScalarMultCommand(char* args);

// --- Main Application Logic ---

int main(void) {
    char input_buffer[INPUT_BUFFER_SIZE];
    char command[INPUT_BUFFER_SIZE];

    system("clear");
    printf("Interactive Matrix Calculator\n");
    printf("Type 'help' for a list of commands.\n\n");

    initializeStorage();

    while (1) {
        printf("> ");
        if (!fgets(input_buffer, INPUT_BUFFER_SIZE, stdin)) {
            break; // End of input
        }

        // Remove trailing newline
        input_buffer[strcspn(input_buffer, "\n")] = 0;

        // Get the first word as the command
        char* token = strtok(input_buffer, " ");
        if (!token) {
            continue;
        }
        strncpy(command, token, INPUT_BUFFER_SIZE - 1);
        command[INPUT_BUFFER_SIZE - 1] = '\0';

        char* args = strtok(NULL, ""); // The rest of the string is arguments

        if (strcmp(command, "help") == 0) {
            printHelp();
        } else if (strcmp(command, "create") == 0) {
            handleCreateCommand(args);
        } else if (strcmp(command, "identity") == 0) {
            handleIdentityCommand(args);
        } else if (strcmp(command, "print") == 0) {
            handlePrintCommand(args);
        } else if (strcmp(command, "list") == 0) {
            handleListCommand();
        } else if (strcmp(command, "add") == 0) {
            handleBinaryOpCommand(args, matrixAddition);
        } else if (strcmp(command, "sub") == 0) {
            handleBinaryOpCommand(args, matrixSubtraction);
        } else if (strcmp(command, "mul") == 0) {
            handleBinaryOpCommand(args, matrixMultiplication);
        } else if (strcmp(command, "transpose") == 0) {
            handleTransposeCommand(args);
        } else if (strcmp(command, "smul") == 0) {
            handleScalarMultCommand(args);
        } else if (strcmp(command, "exit") == 0 || strcmp(command, "quit") == 0) {
            break;
        } else {
            printf("Unknown command: '%s'. Type 'help' for a list of commands.\n", command);
        }
    }

    cleanupStorage();
    printf("Exiting. All matrices have been freed.\n");
    return 0;
}

// --- Helper Functions ---

void initializeStorage() {
    for (int i = 0; i < MAX_MATRICES; i++) {
        named_matrices[i].name = 0;
        named_matrices[i].matrix = NULL;
    }
    matrix_count = 0;
}

void cleanupStorage() {
    for (int i = 0; i < MAX_MATRICES; i++) {
        if (named_matrices[i].matrix) {
            freeMatrix(named_matrices[i].matrix);
            named_matrices[i].matrix = NULL;
        }
    }
}

void printHelp() {
    printf("\n--- Available Commands ---\n");
    printf("  create <Name> <rows> <cols> <value>  - Create a new matrix\n");
    printf("  identity <Name> <size>               - Create a new identity matrix\n");
    printf("  add <Dest> <Src1> <Src2>             - Add two matrices: Dest = Src1 + Src2\n");
    printf("  sub <Dest> <Src1> <Src2>             - Subtract two matrices: Dest = Src1 - Src2\n");
    printf("  mul <Dest> <Src1> <Src2>             - Multiply two matrices: Dest = Src1 * Src2\n");
    printf("  smul <Name> <scalar>                 - Scalar multiplication: Name = Name * scalar\n");
    printf("  transpose <Name>                     - Transpose a square matrix in-place\n");
    printf("  print <Name>                         - Print a matrix\n");
    printf("  list                                 - List all created matrices\n");
    printf("  help                                 - Show this help message\n");
    printf("  exit / quit                          - Exit the program\n");
    printf("Note: Matrix names are single uppercase letters (A-Z).\n\n");
}

void printMatrixNicely(const char* name, const Matrix* matrix) {
    if (!matrix) {
        printf("Matrix %s is NULL.\n", name);
        return;
    }
    printf("Matrix %s (%dx%d):\n", name, matrix->rows, matrix->cols);
    for (int i = 0; i < matrix->rows; i++) {
        printf("  ");
        for (int j = 0; j < matrix->cols; j++) {
            printf("% -8.2f ", matrix->values[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

NamedMatrix* findNamedMatrix(char name) {
    if (!isupper(name)) return NULL;
    for (int i = 0; i < matrix_count; i++) {
        if (named_matrices[i].name == name) {
            return &named_matrices[i];
        }
    }
    return NULL;
}

void addOrUpdateMatrix(char name, Matrix* matrix) {
    if (!matrix) {
        printf("Error: Cannot add a NULL matrix.\n");
        return;
    }
    if (!isupper(name)) {
        printf("Error: Matrix name must be an uppercase letter.\n");
        freeMatrix(matrix);
        return;
    }

    NamedMatrix* existing_matrix = findNamedMatrix(name);
    if (existing_matrix) {
        printf("Updating existing matrix '%c'.\n", name);
        freeMatrix(existing_matrix->matrix);
        existing_matrix->matrix = matrix;
    } else {
        if (matrix_count >= MAX_MATRICES) {
            printf("Error: Maximum number of matrices reached.\n");
            freeMatrix(matrix);
            return;
        }
        named_matrices[matrix_count].name = name;
        named_matrices[matrix_count].matrix = matrix;
        matrix_count++;
        printf("Created new matrix '%c'.\n", name);
    }
}

// --- Command Handlers ---

void handleCreateCommand(char* args) {
    char name;
    int rows, cols;
    float value;
    if (!args || sscanf(args, " %c %d %d %f", &name, &rows, &cols, &value) != 4) {
        printf("Usage: create <Name> <rows> <cols> <value>\n");
        return;
    }
    Matrix* new_matrix = createMatrix(rows, cols, value, false);
    if (new_matrix) {
        addOrUpdateMatrix(name, new_matrix);
    }
}

void handleIdentityCommand(char* args) {
    char name;
    int size;
    if (!args || sscanf(args, " %c %d", &name, &size) != 2) {
        printf("Usage: identity <Name> <size>\n");
        return;
    }
    Matrix* new_matrix = createMatrix(size, size, 0, true);
    if (new_matrix) {
        addOrUpdateMatrix(name, new_matrix);
    }
}

void handlePrintCommand(char* args) {
    char name;
    if (!args || sscanf(args, " %c", &name) != 1) {
        printf("Usage: print <Name>\n");
        return;
    }
    NamedMatrix* named_matrix = findNamedMatrix(name);
    if (named_matrix && named_matrix->matrix) {
        char name_string[2] = {named_matrix->name, '\0'};
        printMatrixNicely(name_string, named_matrix->matrix);
    } else {
        printf("Matrix '%c' not found.\n", name);
    }
}

void handleListCommand() {
    if (matrix_count == 0) {
        printf("No matrices have been created yet.\n");
        return;
    }
    printf("--- Stored Matrices ---\n");
    for (int i = 0; i < matrix_count; i++) {
        Matrix* current_matrix = named_matrices[i].matrix;
        if (current_matrix) {
            printf("  %c: %dx%d\n", named_matrices[i].name, current_matrix->rows, current_matrix->cols);
        }
    }
    printf("\n");
}

void handleBinaryOpCommand(char* args, Matrix* (*op)(Matrix*, Matrix*)) {
    char dest_name, src1_name, src2_name;
    if (!args || sscanf(args, " %c %c %c", &dest_name, &src1_name, &src2_name) != 3) {
        printf("Usage: <op> <Dest> <Src1> <Src2> (e.g., add C A B)\n");
        return;
    }

    NamedMatrix* source_matrix_1 = findNamedMatrix(src1_name);
    NamedMatrix* source_matrix_2 = findNamedMatrix(src2_name);

    if (!source_matrix_1 || !source_matrix_1->matrix) {
        printf("Source matrix '%c' not found.\n", src1_name);
        return;
    }
    if (!source_matrix_2 || !source_matrix_2->matrix) {
        printf("Source matrix '%c' not found.\n", src2_name);
        return;
    }

    Matrix* result_matrix = op(source_matrix_1->matrix, source_matrix_2->matrix);
    if (result_matrix) {
        addOrUpdateMatrix(dest_name, result_matrix);
    }
    // The matrix library functions already print errors on failure
}

void handleTransposeCommand(char* args) {
    char name;
    if (!args || sscanf(args, " %c", &name) != 1) {
        printf("Usage: transpose <Name>\n");
        return;
    }
    NamedMatrix* named_matrix = findNamedMatrix(name);
    if (named_matrix && named_matrix->matrix) {
        transposeMatrix(named_matrix->matrix);
        printf("Matrix '%c' has been transposed.\n", name);
    } else {
        printf("Matrix '%c' not found.\n", name);
    }
}

void handleScalarMultCommand(char* args) {
    char name;
    float scalar;
    if (!args || sscanf(args, " %c %f", &name, &scalar) != 2) {
        printf("Usage: smul <Name> <scalar>\n");
        return;
    }
    NamedMatrix* named_matrix = findNamedMatrix(name);
    if (named_matrix && named_matrix->matrix) {
        scalarMultiplication(named_matrix->matrix, scalar);
        printf("Matrix '%c' has been multiplied by %f.\n", name, scalar);
    } else {
        printf("Matrix '%c' not found.\n", name);
    }
}
