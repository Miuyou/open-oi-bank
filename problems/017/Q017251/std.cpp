#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], a[N], s[N];
long long A[N], B[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = n; i >= 1; --i)
    {
        if (!s[i])
            s[i] = 1;
        A[s[i]] += a[i];
        if (i > 1)
            s[p[i]] += s[i];
    }
    int m = s[1];
    for (int i = 1; i <= m; ++i)
    {
        B[i] = B[i - 1] + A[i] * i;
        A[i] += A[i - 1];
    }
    for (int k = 1; k <= m; ++k)
    {
        int t = m - k + 1;
        cout << B[t] + (k - 1) * A[t] + m * (A[m] - A[t]) << " ";
    }
}
