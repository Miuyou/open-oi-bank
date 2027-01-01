#include <bits/stdc++.h>
using namespace std;
string actual, p[100005];
int low[100005];

int cost(char a, char b)
{
    if (a == b)
        return 0;
    if (a == 'C' && b == 'I')
        return 1;
    return 2;
}
int main()
{
    int n, k, ans = 0;
    cin >> n >> k >> actual;
    for (int j = 0; j < k; ++j)
        low[j] = 3;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i];
        for (int j = 0; j < k; ++j)
            low[j] = min(low[j], cost(actual[j], p[i][j]));
    }
    for (int i = 1; i <= n; ++i)
    {
        bool ok = true;
        for (int j = 0; j < k; ++j)
            if (cost(actual[j], p[i][j]) != low[j])
                ok = false;
        if (ok)
        {
            if (ans)
            {
                cout << 0;
                return 0;
            }
            ans = i;
        }
    }
    cout << ans;
}
