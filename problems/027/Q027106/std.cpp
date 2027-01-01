#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int n, m, ans[N];
long long b[N], t[N], c[N * 2];

long long get(int i, int j)
{
    return b[j] + (n - i) * t[j] + c[m + i - j];
}

void solve(const vector<int> &row, const vector<int> &col)
{
    int h = row.size();
    if (!h)
        return;
    vector<int> a, v;
    for (int j : col)
    {
        while (!v.empty())
        {
            int i = row[v.size() - 1];
            if (get(i, j) >= get(i, v.back()))
                break;
            v.pop_back();
        }
        if ((int)v.size() < h)
            v.push_back(j);
    }
    for (int i = 1; i < h; i += 2)
        a.push_back(row[i]);
    solve(a, v);
    int p = 0;
    for (int i = 0; i < h; i += 2)
    {
        int x = row[i], r = i + 1 < h ? ans[row[i + 1]] : v.back();
        ans[x] = v[p];
        while (v[p] != r)
        {
            ++p;
            if (get(x, v[p]) < get(x, ans[x]))
                ans[x] = v[p];
        }
    }
}

int main()
{
    cin >> n >> m;
    for (int j = 1; j <= m; ++j)
        cin >> b[j];
    for (int j = 1; j <= m; ++j)
        cin >> t[j];
    for (int i = 1; i < n + m; ++i)
        cin >> c[i];
    vector<int> row, col;
    for (int i = 1; i <= n; ++i)
        row.push_back(i);
    for (int i = 1; i <= m; ++i)
        col.push_back(i);
    solve(row, col);
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << " ";
}
