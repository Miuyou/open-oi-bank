#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int a[N];
long long T, ans;
map<long long, int> cnt;
void dfs(int x, long long s)
{
    s += a[x];
    ans += cnt[s - T];
    cnt[s]++;
    for (auto y : v[x])
        dfs(y, s);
    cnt[s]--;
}
int main()
{
    int n;
    cin >> n >> T;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 2; i <= n; ++i)
    {
        int x;
        cin >> x;
        v[x].push_back(i);
    }
    cnt[0] = 1;
    dfs(1, 0);
    cout << ans;
}
