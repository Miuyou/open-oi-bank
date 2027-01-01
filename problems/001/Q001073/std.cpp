#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, b;
    cin >> n >> b;
    bool down = b;
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        char c;
        cin >> c;
        bool now = c == '1';
        if (!down && now)
            ++cnt;
        down = now;
    }
    cout << cnt << ' ' << down;
}
