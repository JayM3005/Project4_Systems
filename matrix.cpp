/***************************************************************/
/* matrix.cpp                                                  */
/***************************************************************/
#include <iostream>
#include <iomanip>
#include <chrono>
#include <cstring>

using namespace std;
using namespace std::chrono;

// Matrix dimensions: 20480 rows x 4096 bytes (1 page per row = 80 MB) // JM
#define ROWS 20480
#define COLS 4096
#define TRIALS 10

// Global 2D array (too large for stack allocation) // JM
char matrix[ROWS][COLS];

// Volatile sink prevents compiler from optimizing away read loops // JM
volatile char readSink;

// Writes a character to every element in row-major order // JM
void writeRow() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            matrix[r][c] = 'A';
        }
    }
}

// Writes a character to every element in column-major order // JM
void writeCol() {
    for (int c = 0; c < COLS; c++) {
        for (int r = 0; r < ROWS; r++) {
            matrix[r][c] = 'B';
        }
    }
}

// Reads every element in row-major order // JM
void readRow() {
    char temp = 0;
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            temp = matrix[r][c];
        }
    }
    readSink = temp;
}

// Reads every element in column-major order // JM
void readCol() {
    char temp = 0;
    for (int c = 0; c < COLS; c++) {
        for (int r = 0; r < ROWS; r++) {
            temp = matrix[r][c];
        }
    }
    readSink = temp;
}

// Runs a given matrix operation TRIALS times and prints average time // JM
void runExperiment(const char* label, void (*operation)()) {
    auto start = high_resolution_clock::now();

    for (int t = 0; t < TRIALS; t++) {
        operation();
    }

    auto stop = high_resolution_clock::now();
    duration<double, milli> totalMs = stop - start;
    double avgMs = totalMs.count() / TRIALS;

    cout << left << setw(14) << label
         << right << setw(12) << fixed << setprecision(3) << avgMs << " ms"
         << setw(14) << fixed << setprecision(3) << totalMs.count() << " ms" << endl;
}

// Optional test to demonstrate stack overflow with local 80 MB array // JM
void testStackAllocation() {
    cout << "Attempting to allocate 80 MB matrix on the stack..." << endl << flush;
    char stackMatrix[ROWS][COLS];
    stackMatrix[0][0] = 'X';
    cout << "Stack allocation succeeded: " << stackMatrix[0][0] << endl;
}

int main(int argc, char** argv) {
    // Check for optional stack overflow demonstration flag // JM
    if (argc > 1 && strcmp(argv[1], "--test-stack") == 0) {
        testStackAllocation();
        return 0;
    }

    cout << "Matrix Size: " << ROWS << " x " << COLS
         << " (" << (ROWS * COLS) / (1024 * 1024) << " MB)" << endl;
    cout << "Trials per operation: " << TRIALS << endl << endl;

    cout << left << setw(14) << "Operation"
         << right << setw(15) << "Average Time"
         << setw(17) << "Total (10 runs)" << endl;
    cout << string(46, '-') << endl;

    // Execute all four memory access benchmarks // JM
    runExperiment("Write Row", writeRow);
    runExperiment("Write Col", writeCol);
    runExperiment("Read Row", readRow);
    runExperiment("Read Col", readCol);

    return 0;
}