#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int pw[N], a[N];
int main()
{
    int q, m;
    scanf("%d%d", &q, &m);
    pw[0] = 1 % m;
    for (int i = 1; i <= q; ++i)
        pw[i] = 10LL * pw[i - 1] % m;
    int l = 1, r = 0, v = 0;
    while (q--)
    {
        int op;
        scanf("%d", &op);
        if (op == 1)
        {
            scanf("%d", &a[++r]);
            v = (10LL * v + a[r]) % m;
        }
        else
        {
            v = (v + m - 1LL * a[l] * pw[r - l] % m) % m;
            ++l;
        }
        printf("%d\n", v);
    }
}
