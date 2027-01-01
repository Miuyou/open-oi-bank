#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n;
    long long x, y;
    cin >> n >> x >> y;
    for (int i = 1; i <= n; ++i)
    {
        int op;
        cin >> op;
        if (op == 1)
            x += y;
        if (op == 2)
            y -= 2 * x;
        if (op == 3)
            x += 3 * y;
        if (op == 4)
            y -= 4 * x;
        cout << x << " " << y << "\n";
    }
    return 0;
}
