#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, mx = INT_MIN, id = 0, cnt = 0, bad = 0, p = 0, c = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int a, x, y;
        cin >> a >> x >> y;
        if (a > mx)
        {
            mx = a;
            id = i;
            cnt = 1;
        }
        else if (a == mx)
            cnt++;
        if (!bad && (x != id || y != cnt))
        {
            bad = i;
            p = id;
            c = cnt;
        }
    }
    if (bad)
        cout << bad << " " << p << " " << c;
    else
        cout << 0;
}
