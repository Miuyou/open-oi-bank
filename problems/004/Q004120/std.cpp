#include <bits/stdc++.h>
using namespace std;
const int N = 3010;
char g[N][N];
vector<int> a, ans;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%s", g[i] + 1);
        a.push_back(i);
    }
    while (!a.empty())
    {
        int best = -1, x = 0;
        for (int i : a)
        {
            int cnt = 0;
            for (int j : a)
                cnt += g[i][j] == '1';
            if (cnt > best)
            {
                best = cnt;
                x = i;
            }
        }
        ans.push_back(x);
        vector<int> b;
        for (int i : a)
        {
            if (i != x && g[x][i] == '0')
                b.push_back(i);
        }
        a.swap(b);
    }
    cout << ans.size();
    for (int i : ans)
        cout << " " << i;
}
