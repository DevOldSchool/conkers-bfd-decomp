extern int g;
extern int *gp;
extern void use(int *p);

int through_global(int i) {
    int a = g;
    *gp = i;
    return a + g;
}

int through_param(int *p, int i) {
    int a;
    use(p);
    a = g;
    *p = i;
    return a + g;
}

float sum(float *v) {
    return v[0] * v[1] + v[2] * v[3] + v[4];
}
