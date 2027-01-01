#include <bits/stdc++.h>
using namespace std;
long long f[500005];
int q[500005];
int main()
{
    int n, k, l = 0, r = 1;
    cin >> n >> k;
    long long sum = 0;
    q[0] = 0;
    for (int i = 1; i <= n + 1; ++i)
    {
        int a = 0;
        if (i <= n)
            scanf("%d", &a);
        sum += a;
        while (q[l] < i - k - 1)
            ++l;
        f[i] = f[q[l]] + a;
        while (l < r && f[q[r - 1]] >= f[i])
            --r;
        q[r++] = i;
    }
    cout << sum - f[n + 1];
}
