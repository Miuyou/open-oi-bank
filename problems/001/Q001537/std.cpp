#include <bits/stdc++.h>
using namespace std;
int a[5010];
vector<int> v[100010];
int main()
{
    int n, l, w, m = 0, ans = 0;
    cin >> n >> l >> w;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        int x = (a[i] - l) / w;
        m = max(m, x);
        v[x].push_back(i);
        int j = v[x].size() - 1;
        while (j && a[v[x][j - 1]] > a[i])
        {
            v[x][j] = v[x][j - 1];
            j--;
            ans++;
        }
        v[x][j] = i;
    }
    cout << ans << "\n";
    int cnt = 0;
    for (int i = 0; i <= m; ++i)
        for (int x : v[i])
        {
            if (cnt)
                cout << " ";
            cout << x;
            cnt++;
        }
}
