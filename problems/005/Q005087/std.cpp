#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, k, a[N], b[N];
struct node
{
    int i, j;
    bool operator<(const node &p) const
    {
        return a[i] + b[j] > a[p.i] + b[p.j];
    }
};
priority_queue<node> q;
int main()
{
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int j = 1; j <= m; ++j)
        cin >> b[j];
    sort(b + 1, b + m + 1);
    for (int i = 1; i <= n; ++i)
        q.push({i, 1});
    long long sum = 0;
    int x = 0;
    while (k--)
    {
        auto [i, j] = q.top();
        q.pop();
        x = a[i] + b[j];
        sum += x;
        if (j < m)
            q.push({i, j + 1});
    }
    cout << sum << " " << x;
}
