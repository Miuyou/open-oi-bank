#include <bits/stdc++.h>
using namespace std;
int main()
{
    int h, m, s;
    cin >> h >> m >> s;
    int t = (h % 12) * 3600 + m * 60 + s;
    int all = 360 * 3600;
    int d = t * 330 % all;
    cout << min(d, all - d);
}
