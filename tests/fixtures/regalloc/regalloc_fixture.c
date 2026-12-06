extern int D_table[];
int helper(int *list, int index);

int fixture_calls(int *list, int count, int scale) {
    int total = 0;
    int i;

    for (i = 0; i < count; i++) {
        total += helper(list, i) * scale + 0x12345;
    }
    if (total > count) {
        D_table[1] = total;
    }
    return total + count;
}

float fixture_leaf(float *values, int first, int second) {
    float low = values[first];
    float high = values[second];

    if (low > high) {
        return low - high;
    }
    return (high - low) * 0.5f;
}
