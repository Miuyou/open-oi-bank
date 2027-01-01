#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int m, k;
        cin >> m >> k;
        int s = m;
        while (k > 1 && s)
        {
            s = (s - 1) & m;
            k--;
        }
        cout << (k == 1 ? s : -1) << "\n";
    }
}
