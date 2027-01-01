#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
string a[N], s;
bool ok[N][N];
int n, m, k, need[26], ans;
void scan(int x, int len, bool col)
{
    int cnt[26] = {};
    vector<int> d(len + 1);
    for (int i = 0; i < len; ++i)
    {
        ++cnt[(col ? a[i][x] : a[x][i]) - 'a'];
        if (i >= k)
            --cnt[(col ? a[i - k][x] : a[x][i - k]) - 'a'];
        if (i + 1 >= k && equal(cnt, cnt + 26, need))
        {
            ++d[i - k + 1];
            --d[i + 1];
        }
    }
    int sum = 0;
    for (int i = 0; i < len; ++i)
    {
        sum += d[i];
        if (!col)
            ok[x][i] = sum > 0;
        else if (sum && ok[i][x])
            ++ans;
    }
}
int main()
{
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    cin >> s;
    k = s.size();
    for (char c : s)
        ++need[c - 'a'];
    for (int i = 0; i < n; ++i)
        scan(i, m, false);
    for (int i = 0; i < m; ++i)
        scan(i, n, true);
    cout << ans;
}
