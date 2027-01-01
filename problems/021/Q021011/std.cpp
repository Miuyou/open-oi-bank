#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int n, a[N], b[N], tr[N];
long long f[N];
void add(int i)
{
    for (; i <= n; i += i & -i)
        ++tr[i];
}
int sum(int i)
{
    int s = 0;
    for (; i; i -= i & -i)
        s += tr[i];
    return s;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        b[i] = a[i];
    }
    sort(b + 1, b + n + 1);
    int m = unique(b + 1, b + n + 1) - b - 1;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        cin >> w;
        int j = lower_bound(b + 1, b + m + 1, a[i]) - b;
        f[i - 1 - sum(j)] += w;
        add(j);
    }
    for (int i = n - 2; i; --i)
        f[i] += f[i + 1];
    for (int i = 1; i < n; ++i)
        cout << f[i] << (i + 1 == n ? '\n' : ' ');
}
