#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
long long l[N], r[N], low[N], in[N];
int a[N], b[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        scanf("%d%lld%lld%d%d", &p, &l[i], &r[i], &a[i], &b[i]);
        if (p)
            v[p].push_back(i);
    }
    for (int i = n; i >= 1; --i)
    {
        low[i] = a[i];
        long long high = b[i];
        for (int y : v[i])
        {
            low[i] += l[y];
            high += r[y];
        }
        l[i] = max(l[i], low[i]);
        r[i] = min(r[i], high);
        if (l[i] > r[i])
        {
            cout << "NO";
            return 0;
        }
    }
    cout << l[1] << " " << r[1] << "\n";
    in[1] = l[1];
    for (int i = 1; i <= n; ++i)
    {
        long long left = in[i] - low[i];
        int z = min(left, 1LL * b[i] - a[i]);
        left -= z;
        for (int y : v[i])
        {
            long long w = min(left, r[y] - l[y]);
            in[y] = l[y] + w;
            left -= w;
        }
        printf("%d%c", a[i] + z, i == n ? '\n' : ' ');
    }
}
