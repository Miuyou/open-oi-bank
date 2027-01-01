#include <bits/stdc++.h>
using namespace std;
int last[500010];
int main()
{
    int n, l = 1, cnt = 0, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        if (last[x] >= l)
        {
            cnt++;
            ans = max(ans, i - last[x] + 1);
            l = last[x] + 1;
        }
        last[x] = i;
    }
    cout << cnt << " " << ans;
}
