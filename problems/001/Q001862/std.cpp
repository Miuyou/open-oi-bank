#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l[N], r[N];
bool ok[N];
int main()
{
    int n, s, cnt = 1;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &l[i], &r[i]);
    ok[s] = true;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        if (!ok[x])
        {
            cout << i - 1 << " " << cnt;
            return 0;
        }
        cnt--;
        if (l[x])
        {
            ok[l[x]] = true;
            cnt++;
        }
        if (r[x])
        {
            ok[r[x]] = true;
            cnt++;
        }
    }
    cout << n << " " << 0;
}
