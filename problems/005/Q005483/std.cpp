#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
vector<int> v[N];

int k;
long long ans = 1;
void dfs(int x, int p)
{
    int c = k - 1 - (p != 0);
    for (int y : v[x])
        if (y != p)
        {
            ans = ans * max(0, c) % 998244353;
            --c;
            dfs(y, x);
        }
}

int main()
{
    cin >> n >> k;
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    cout << ans;
}
