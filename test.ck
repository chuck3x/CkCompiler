int global_var;

int main() {
    int i, j;
    float matrix[5][10];
    char c;

    i = 0;
    global_var = 100;
    global_var += 50;
    c = 'A';

    while (i < 5) {
        matrix[i][0] = i * 10.0;
        i++;

        if (i == 3) {
            break;
        }
    }

    for (j = 0; j < 10; ++j) {
        if (j == 0) {
            continue;
        }
        
        if (matrix[2][0] == 20.0) {
            matrix[0][j] = global_var / j;
        } else {
            matrix[0][j] = -1.0;
        }
    }
    
    "This is a test string";
}