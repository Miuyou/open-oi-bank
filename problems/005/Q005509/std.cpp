#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;

int d[N], cnt[N];
long long s[N];
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> d[i];
        cnt[d[i]]++;
    }
    bool ok = cnt[0] == 1;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        if (d[i])
            --x;
        if (x < 0)
            ok = 0;
        s[d[i]] += x;
    }
    for (int i = 1; i <= n; ++i)
        if (cnt[i] > s[i - 1])
            ok = 0;
    puts(ok ? "YES" : "NO");
}
