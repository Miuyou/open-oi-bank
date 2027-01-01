#include <bits/stdc++.h>
using namespace std;

int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int x, y, z, c;
        cin >> x >> y >> z >> c;
        int v[4] = {x && y, x & y, x || y, x | y};
        int cnt[4] = {x != 0, 1, x == 0, 1};
        for (int i = 0; i < 4; ++i)
            cout << (v[i] == z && cnt[i] == c);
        cout << "\n";
    }
}
