#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
long long v[N];
int t[N], q[N];
int main()
{
    int n, d, l = 1, r = 0;
    long long c;
    cin >> n >> d >> c;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d%d", &t[i], &x);
        while (l <= r && t[i] - t[q[l]] > d)
            l++;
        if (l > r)
            puts("0 0");
        else
            printf("%d %lld\n", q[l], v[q[l]] - c * t[i]);
        v[i] = x + c * t[i];
        while (l <= r && v[q[r]] <= v[i])
            r--;
        q[++r] = i;
    }
}
