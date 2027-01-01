#include <bits/stdc++.h>
using namespace std;
int pos[1 << 16];
int main()
{
    string s;
    cin >> s;
    memset(pos, -1, sizeof(pos));
    pos[0] = 0;
    int t = 0, len = 0, l = 1;
    for (int i = 1; i <= (int)s.size(); ++i)
    {
        t ^= 1 << (s[i - 1] - 'a');
        for (int j = 0; j <= 16; ++j)
        {
            int x = j == 16 ? t : t ^ (1 << j);
            if (pos[x] != -1 && i - pos[x] > len)
            {
                len = i - pos[x];
                l = pos[x] + 1;
            }
        }
        if (pos[t] == -1)
            pos[t] = i;
    }
    cout << len << " " << l;
}
