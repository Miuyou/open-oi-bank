#include <bits/stdc++.h>
using namespace std;
int get(int x)
{
    if (x < 2)
        return -1;
    for (int d = 2; d <= x / d; ++d)
        if (x % d == 0)
            return d;
    return 0;
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int x;
        cin >> x;
        cout << get(x) << '\n';
    }
}
