#include <bits/stdc++.h>
using namespace std;
long long a[200010], p[200010];
map<long long, int> cnt;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        p[i] = p[i - 1] ^ a[i];
    }
    int b = n + 1;
    bool win = false;
    long long x = 0, y = 0;
    for (int l = n; l; --l)
    {
        if (a[l] >= 2)
        {
            while (b > l)
                ++cnt[p[--b]];
            win = true;
        }
        else if (a[l] == 1)
            win = !win;
        if (b > n)
            continue;
        int lost = cnt[p[l - 1]];
        if (win)
            y += lost;
        else
            x += n - b + 1 - lost;
    }
    cout << x << " " << y;
}
