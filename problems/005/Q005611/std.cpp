#include <bits/stdc++.h>
using namespace std;
const int N = 32770;
const long long inf = 1LL << 62;

struct node
{
    int x;
    long long d;
    bool operator<(const node &b) const
    {
        return d > b.d;
    }
};
int n, m;

int w[110], b[110], c[110];
long long d[N];
priority_queue<node> q;
int main()
{
    int s, t;
    cin >> n >> m >> s >> t;
    for (int i = 1; i <= m; ++i)
        cin >> w[i] >> b[i] >> c[i];
    fill(d, d + (1 << n), inf);
    d[s] = 0;
    q.push({s, 0});
    while (!q.empty())
    {
        auto [x, z] = q.top();
        q.pop();
        if (d[x] != z)
            continue;
        for (int i = 1; i <= m; ++i)
        {
            int y = (x & ~b[i]) | c[i];
            if (d[y] > z + w[i])
            {
                d[y] = z + w[i];
                q.push({y, d[y]});
            }
        }
    }
    cout << (d[t] == inf ? -1 : d[t]);
}
