#include <bits/stdc++.h>
using namespace std;
int main()
{
    unsigned long long x;
    int n, q;
    cin >> n >> x >> q;
    auto all = (1ULL << n) - 1;
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        x ^= (1ULL << (r + 1)) - (1ULL << l);
        printf("%llu\n", all ^ x);
    }
}
