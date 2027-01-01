#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int t[N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        scanf("%d", &a);
        sum += a / m;
        t[i] = m - a % m;
    }
    sort(t + 1, t + n + 1);
    t[n + 1] = m;
    while (q--)
    {
        long long s;
        scanf("%lld", &s);
        s -= sum;
        if (s < 0 || s > n)
            puts("0");
        else
            printf("%d\n", t[s + 1] - t[s]);
    }
}
