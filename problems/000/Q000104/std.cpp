#include <bits/stdc++.h>
using namespace std;
const int N = 5000 + 10;
bool vis[N];
int main()
{
    int m, k, sum = 0, ans = 0, cnt = 0;
    cin >> m >> k;
    for (int i = 0; i < m; ++i)
        vis[i * i % m] = 1;
    for (int i = 0; i < k; ++i)
        sum += vis[i];
    for (int i = 0; i < m; ++i)
    {
        if (sum > ans)
        {
            ans = sum;
            cnt = 1;
        }
        else if (sum == ans)
            ++cnt;
        sum += vis[(i + k) % m] - vis[i];
    }
    cout << ans << " " << cnt;
}
