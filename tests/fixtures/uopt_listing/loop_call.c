extern int g(int);
int f(int *p, int n) { int i, s = 0; for (i = 0; i < n; i++) s += g(p[i]) * p[i+1]; return s + n; }
