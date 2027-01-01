#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int x[N], y[N];
map<int, int> a, b;
int main()
{
    int n, l = 1;
    cin >> n;
    long long ans = 0;
    for (int r = 1; r <= n; ++r)
    {
        cin >> x[r] >> y[r];
        int p = a[x[r]], q = b[y[r]];
        if (p >= l && y[p] != y[r])
            l = p + 1;
        if (q >= l && x[q] != x[r])
            l = q + 1;
        a[x[r]] = b[y[r]] = r;
        ans += r - l + 1;
    }
    cout << ans;
}
