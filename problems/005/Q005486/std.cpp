#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
vector<int> v[N];

int cnt[N], ans[N], sum;
void dfs(int x, int p)
{
    for (int y : v[x])
        if (y != p)
        {
            dfs(y, x);
            cnt[x] += cnt[y] == 0;
        }
    sum += cnt[x] > 0;
}
void work(int x, int p, int freep)
{
    int k = cnt[x] + freep;
    ans[x] = sum - (k > 0);
    for (int y : v[x])
        if (y != p)
            work(y, x, k == (cnt[y] == 0));
}

int main()
{
    cin >> n;
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    work(1, 0, 0);
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << (i == n ? '\n' : ' ');
}
