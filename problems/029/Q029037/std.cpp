#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n;
    cin >> n;
    int u = 0, v = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x, y, z;
        cin >> x >> y >> z;
        if (x >= y)
        {
            cout << "CD BCD D\n";
            if (!u)
                u = i;
            if (!v)
                v = i;
        }
        else if (y >= z)
        {
            cout << "BCD CD BCD\n";
            if (!u)
                u = i;
        }
        else
        {
            cout << "ACD ACD ACD\n";
        }
    }
    cout << u << " " << v << "\n";
}
