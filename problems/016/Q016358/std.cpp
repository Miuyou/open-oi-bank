#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int tr[N][2], tot;
vector<long long> a[N];
vector<long long> dfs(int x)
{
    auto b = move(a[x]);
    sort(b.begin(), b.end());
    for (int i = 0; i < 2; ++i)
    {
        if (!tr[x][i])
            continue;
        auto c = dfs(tr[x][i]);
        vector<long long> d(b.size() + c.size());
        merge(b.begin(), b.end(), c.begin(), c.end(), d.begin());
        b.swap(d);
    }
    if (x)
        for (int i = 0; i < (int)b.size(); ++i)
            b[i] += i;
    return b;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        int c, x = 0;
        cin >> s >> c;
        for (char ch : s)
        {
            int v = ch - '0';
            if (!tr[x][v])
                tr[x][v] = ++tot;
            x = tr[x][v];
        }
        a[x].push_back(c);
    }
    auto b = dfs(0);
    long long sum = 0;
    for (int i = 0; i < n; ++i)
    {
        sum += b[i];
        cout << sum << (i + 1 == n ? "\n" : " ");
    }
}
