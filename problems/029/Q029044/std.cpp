#include <bits/stdc++.h>
using namespace std;
const int N = 300 + 10;
char a[N][N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    int r = 0, b = 0, t = 0;
    vector<pair<int, int>> ans;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i][i] == '0')
            ++r;
        for (int j = 1; j <= n; ++j)
        {
            if (i < j && a[i][j] == '1' && a[j][i] == '1')
                ++b;
            bool mid = false;
            for (int k = 1; k <= n; ++k)
            {
                if (k != i && k != j && a[i][k] == '1' && a[k][j] == '1')
                {
                    mid = true;
                    break;
                }
            }
            if (a[i][j] == '0')
                t += mid;
            else if (i != j && !mid)
                ans.push_back({i, j});
        }
    }
    if (r || b || t)
    {
        cout << "-1 " << r << " " << b << " " << t << "\n";
        return 0;
    }
    cout << ans.size() << "\n";
    for (auto [x, y] : ans)
        cout << x << " " << y << "\n";
}
