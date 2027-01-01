#include <bits/stdc++.h>
using namespace std;
const int K = 60;
long long c[K + 1][K + 1];
int main()
{
    c[0][0] = 1;
    for (int i = 1; i <= K; ++i)
    {
        c[i][0] = 1;
        for (int j = 1; j <= i; ++j)
            c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
    }
    int q;
    cin >> q;
    while (q--)
    {
        int k, d, r;
        scanf("%d%d%d", &k, &d, &r);
        if (!d)
            printf("%d\n", k == r);
        else if (r >= k)
            printf("0\n");
        else
            printf("%lld\n", c[k - r - 1][d - 1]);
    }
}
