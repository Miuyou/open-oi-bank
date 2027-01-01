#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[500005];
int q[500005];
int main()
{
    int n, a, b, l = 0, r = 0;
    cin >> n >> a >> b;
    for (int i = 1; i <= n; ++i)
    {
        int c;
        scanf("%d", &c);
        int j = i - a;
        if (j >= 0 && f[j] != inf)
        {
            while (l < r && f[q[r - 1]] >= f[j])
                --r;
            q[r++] = j;
        }
        while (l < r && q[l] < i - b)
            ++l;
        f[i] = inf;
        if (c != -1 && l < r)
            f[i] = f[q[l]] + c;
    }
    if (f[n] == inf)
        cout << -1;
    else
        cout << f[n];
}
