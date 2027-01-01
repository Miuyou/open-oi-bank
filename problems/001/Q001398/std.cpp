#include <bits/stdc++.h>
using namespace std;
int a[1000010], b[1000010], last[1000010];
long long drop[1000010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int k;
        cin >> a[i] >> b[i] >> k;
        while (k--)
        {
            int j;
            cin >> j;
            last[j] = i;
        }
    }
    for (int i = 1; i <= n; ++i)
        if (last[i])
            drop[last[i]] += a[i];
    long long cur = 0, ans = 0;
    int id = 0;
    char op = 'R';
    for (int i = 1; i <= n; ++i)
    {
        if (cur + b[i] > ans)
        {
            ans = cur + b[i];
            id = i;
            op = 'R';
        }
        cur -= drop[i];
        if (cur + a[i] + b[i] > ans)
        {
            ans = cur + a[i] + b[i];
            id = i;
            op = 'W';
        }
        if (last[i])
            cur += a[i];
    }
    cout << ans << " " << id << " " << op;
}
