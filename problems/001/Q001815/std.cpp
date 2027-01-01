#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
long long countPairs(int n, bool self)
{
    map<vector<int>, int> cnt;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (self)
            v[i].push_back(i);
        sort(v[i].begin(), v[i].end());
        ans += cnt[v[i]]++;
    }
    return ans;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    long long a = countPairs(n, false);
    long long b = countPairs(n, true);
    cout << a << " " << b;
}
