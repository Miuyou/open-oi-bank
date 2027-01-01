#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
int x[N], y[N];
vector<int> cand;
void collect(int d, int h)
{
    for (int i = 1; i <= d / i; ++i)
    {
        if (d % i)
            continue;
        if (i >= 2 && i <= h)
            cand.push_back(i);
        int j = d / i;
        if (j >= 2 && j <= h)
            cand.push_back(j);
    }
}
int main()
{
    int n, h, used = 0;
    cin >> n >> h;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i] >> y[i];
        if (x[i] > y[i] && used < 2)
        {
            collect(x[i] - y[i], h);
            ++used;
        }
    }
    sort(cand.begin(), cand.end());
    cand.erase(unique(cand.begin(), cand.end()), cand.end());
    vector<pair<int, int>> ans;
    for (int m : cand)
    {
        int pos = 0;
        for (int i = 1; i <= n; ++i)
        {
            if (x[i] % m == y[i])
                continue;
            if (pos)
            {
                pos = -1;
                break;
            }
            pos = i;
        }
        if (pos > 0)
            ans.push_back({m, pos});
    }
    cout << ans.size() << "\n";
    for (auto [m, i] : ans)
        cout << m << " " << i << "\n";
}
