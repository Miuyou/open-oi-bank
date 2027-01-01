#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
long long s[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        s[i] = s[i - 1] + x;
    }
    long long z = 0;
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        int l = ((x + z) % n + n) % n + 1;
        int r = ((y + z) % n + n) % n + 1;
        z = s[r] - s[l - 1];
        if (l > r)
            z += s[n];
        printf("%lld\n", z);
    }
}
