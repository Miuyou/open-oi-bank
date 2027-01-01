#include <bits/stdc++.h>
using namespace std;
vector<int> a[2], b[2];
void read(int n, vector<int> v[])
{
    while (n--)
    {
        string s;
        int c;
        cin >> s >> c;
        v[c].push_back(s.size());
    }
}
int main()
{
    int n, m;
    cin >> n >> m;
    read(n, a);
    read(m, b);
    int ans = 0;
    for (int c = 0; c < 2; ++c)
    {
        if (a[c].size() > b[c].size())
        {
            cout << -1;
            return 0;
        }
        sort(a[c].begin(), a[c].end());
        sort(b[c].begin(), b[c].end());
        for (int i = 0; i < (int)a[c].size(); ++i)
            ans = max(ans, b[c][i] - a[c][i]);
    }
    cout << ans;
}
