#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int from[N], cnt[N];

int join(int a, int b)
{
    if (a == 0 || a == b)
        return b;
    if (b == 0)
        return a;
    return -1;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        char t;
        cin >> t;
        if (t == 'D')
            from[i] = i;
        if (t == 'A' || t == 'Q')
        {
            int x, y;
            cin >> x >> y;
            from[i] = join(from[x], from[y]);
            if (t == 'Q' && from[i] > 0)
                ++cnt[from[i]];
        }
    }
    int pos = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (from[i] == i && (!pos || cnt[i] > cnt[pos]))
            pos = i;
    }
    cout << cnt[pos] << ' ' << pos;
}
