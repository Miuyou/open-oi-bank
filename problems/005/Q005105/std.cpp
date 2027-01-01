#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N], mx[N];
map<int, int> id;
set<int> vis;
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        if (!id.count(x))
            id[x] = id.size() + 1;
        a[i] = id.size();
    }
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        vis.insert(x);
        b[i] = vis.size();
        mx[i] = max(mx[i - 1], id.count(x) ? id[x] : n + 1);
    }
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        puts(a[x] == b[y] && b[y] == mx[y] ? "Yes" : "No");
    }
}
