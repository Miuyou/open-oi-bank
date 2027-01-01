#include <bits/stdc++.h>
using namespace std;
bool single(int m)
{
    if (m == 2 || m == 4)
        return true;
    if (m % 4 == 0)
        return false;
    if (m % 2 == 0)
        m /= 2;
    for (int i = 3; i <= m / i; i += 2)
    {
        if (m % i)
            continue;
        while (m % i == 0)
            m /= i;
        return m == 1;
    }
    return true;
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int m;
        cin >> m;
        cout << (single(m) ? m - 1 : 1) << '\n';
    }
}
