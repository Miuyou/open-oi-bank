#include <bits/stdc++.h>
using namespace std;
int main()
{
    __int128 cnt[8] = {};
    for (int i = 0; i < 8; ++i)
    {
        int x;
        cin >> x;
        for (int j = 0; j < 8; ++j)
            if ((i & j) == j)
                cnt[j] += x;
    }
    for (int i = 1; i < 8; i *= 2)
    {
        for (int j = 1; j < i; j *= 2)
        {
            if (cnt[i | j] * cnt[0] != cnt[i] * cnt[j])
            {
                cout << "NO";
                return 0;
            }
        }
    }
    cout << (cnt[7] * cnt[0] * cnt[0] == cnt[1] * cnt[2] * cnt[4] ? "ALL" : "PAIR");
}
