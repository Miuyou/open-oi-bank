#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int l[N], r[N], p[N];
bool cmp(int x, int y)
{
    if ((l[x] > 0) != (l[y] > 0))
        return l[x] > 0;
    return r[x] > r[y];
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int d;
        scanf("%d%d%d", &d, &l[i], &r[i]);
        v[d].push_back(i);
    }
    if (v[0].size() != 1)
    {
        cout << "NO";
        return 0;
    }
    int ans = n;
    for (int i = 0; i < n; ++i)
    {
        sort(v[i].begin(), v[i].end(), cmp);
        int rest = v[i + 1].size();
        for (int x : v[i])
        {
            if (rest < l[x])
            {
                cout << "NO";
                return 0;
            }
            rest -= l[x];
        }
        int j = 0;
        for (int x : v[i])
        {
            int d = l[x] + min(rest, r[x] - l[x]);
            rest -= d - l[x];
            if (d)
                --ans;
            while (d--)
                p[v[i + 1][j++]] = x;
        }
        if (rest)
        {
            cout << "NO";
            return 0;
        }
    }
    cout << ans << "\n";
    for (int i = 1; i <= n; ++i)
        printf("%d%c", p[i], i == n ? '\n' : ' ');
}
