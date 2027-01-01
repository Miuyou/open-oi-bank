#include <bits/stdc++.h>
using namespace std;
const int N = 500010, M = 1 << 20;
int head[M], nxt[N], cnt[N], tot;
unsigned long long a[N];
int main()
{
    int n;
    cin >> n;
    mt19937_64 gen(chrono::steady_clock::now().time_since_epoch().count());
    unsigned long long k = gen() | 1;
    for (int i = 1; i <= n; ++i)
    {
        unsigned long long x;
        scanf("%llu", &x);
        int h = (k * x) >> 44, j = head[h];
        while (j && a[j] != x)
            j = nxt[j];
        if (!j)
        {
            j = ++tot;
            a[j] = x;
            nxt[j] = head[h];
            head[h] = j;
        }
        printf("%d%c", cnt[j]++, i == n ? '\n' : ' ');
    }
}
