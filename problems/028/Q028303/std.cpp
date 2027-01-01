#include <bits/stdc++.h>
using namespace std;
using Row = vector<pair<int, int>>;
const int N = 100005;

map<Row, int> id[2];
map<pair<int, int>, int> both;
int cnt[2][N];

int read(int t, int n)
{
    Row a(n);
    int g = 0;
    for (auto &[x, w] : a)
    {
        cin >> x >> w;
        g = gcd(g, w);
    }
    sort(a.begin(), a.end());
    for (auto &[x, w] : a)
        w /= g;
    int &k = id[t][a];
    if (!k)
        k = id[t].size();
    return k;
}

int main()
{
    int n;
    cin >> n;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int w, a, b;
        cin >> w >> a >> b;
        int x = read(0, a), y = read(1, b);
        int &z = both[{x, y}];
        ans += cnt[0][x] + cnt[1][y] - z;
        ++cnt[0][x];
        ++cnt[1][y];
        ++z;
    }
    cout << ans << "\n";
    return 0;
}
