#include <bits/stdc++.h>
using namespace std;
int a[200010], p[200010];
vector<pair<int, int>> ans;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        p[a[i]] = i;
    }
    for (int i = 1; i <= n; ++i)
        if (a[i] != i)
        {
            int j = p[i];
            ans.push_back({i, j});
            swap(a[i], a[j]);
            p[i] = i;
            p[a[j]] = j;
        }
    cout << ans.size() << "\n";
    for (auto [x, y] : ans)
        cout << x << " " << y << "\n";
}
