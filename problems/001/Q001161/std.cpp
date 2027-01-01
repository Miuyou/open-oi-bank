#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, s = 0, best = 0, cnt = 0, start = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        char c;
        cin >> c;
        if (c == 'L')
        {
            s = 0;
            continue;
        }
        ++s;
        if (s > best)
        {
            best = s;
            cnt = 1;
            start = i - s + 1;
        }
        else if (s == best)
            ++cnt;
    }
    cout << best << ' ' << cnt << ' ' << start;
}
