#include <stdio.h>

long pthFactor(long n, long p) {
    long small[7000], large[7000];
    int sc = 0, lc = 0;

    for (long i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            small[sc++] = i;
            if (i != n / i)
                large[lc++] = n / i;
        }
    }

    long total = sc + lc;
    if (p > total) return 0;

    if (p <= sc)
        return small[p - 1];

    return large[lc - (p - sc)];
}

int main() {
    long n, p;
    scanf("%ld %ld", &n, &p);
    printf("%ld\n", pthFactor(n, p));
    return 0;
}
