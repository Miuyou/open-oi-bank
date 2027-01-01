#include <bits/stdc++.h>
using namespace std;
int f[500005], q[500005];
int main()
{
    int n, k;
    cin >> n >> k;
    int l = 0, r = 1;
    q[0] = 0;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        while (q[l] < i - k)
            ++l;
        f[i] = max(a, f[q[l]]);
        while (l < r && f[q[r - 1]] >= f[i])
            --r;
        q[r++] = i;
    }
    cout << f[n];
}
