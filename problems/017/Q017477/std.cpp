#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int a[N], c[N], q[N], last[510][510];
long long f[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    int low = 0, l = 1, r = 0;
    for (int i = 1; i <= n; ++i)
    {
        low = max(low, i - k);
        if (i >= 2)
        {
            int &p = last[a[i - 1]][a[i]];
            low = max(low, p);
            p = i - 1;
        }
        int j = i - 1;
        while (l <= r && f[q[r]] + c[q[r] + 1] >= f[j] + c[i])
            --r;
        q[++r] = j;
        while (q[l] < low)
            ++l;
        f[i] = f[q[l]] + c[q[l] + 1];
    }
    cout << f[n];
}
