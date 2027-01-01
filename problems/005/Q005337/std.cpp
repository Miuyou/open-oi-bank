#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;

vector<int> v[N];
void read()
{
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
}

int main()
{
    int q;
    cin >> n >> m >> q;
    read();
    for (int i = 1; i <= n; ++i)
        sort(v[i].begin(), v[i].end());
    while (q--)
    {
        int x, k;
        cin >> x >> k;
        int t = v[x].size();
        cout << t << " " << (k <= t ? v[x][k - 1] : 0) << "\n";
    }
}
