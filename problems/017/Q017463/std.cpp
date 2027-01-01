#include <bits/stdc++.h>
using namespace std;
struct moveinfo
{
    long long x, y;
    int d;
};
moveinfo join(moveinfo a, moveinfo b)
{
    for (int i = 0; i < a.d; ++i)
    {
        long long t = b.x;
        b.x = -b.y;
        b.y = t;
    }
    return {a.x + b.x, a.y + b.y, (a.d + b.d) % 4};
}
int main()
{
    int n;
    cin >> n;
    moveinfo ans = {};
    for (int i = 1; i <= n; ++i)
    {
        string s;
        long long t;
        cin >> s >> t;
        moveinfo a = {};
        for (char c : s)
        {
            if (c == 'F')
                a = join(a, {1, 0, 0});
            else if (c == 'L')
                a = join(a, {0, 0, 1});
            else
                a = join(a, {0, 0, 3});
        }
        for (; t; t >>= 1, a = join(a, a))
            if (t & 1)
                ans = join(ans, a);
    }
    cout << ans.x << " " << ans.y << " " << ans.d;
}
