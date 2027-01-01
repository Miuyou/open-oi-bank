#include <bits/stdc++.h>
using namespace std;
bool declared[200005], definedHere[200005], used[200005];

int main()
{
    int m, n, add = 0, missing = 0;
    cin >> m >> n;
    for (int j = 1; j <= n; ++j)
    {
        char c;
        int i;
        cin >> c >> i;
        if (c == 'C')
        {
            used[i] = true;
            if (!declared[i])
                ++add;
        }
        if (c == 'F')
            definedHere[i] = true;
        declared[i] = true;
    }
    for (int i = 1; i <= m; ++i)
        if (used[i] && !definedHere[i])
            ++missing;
    cout << add << ' ' << missing;
}
