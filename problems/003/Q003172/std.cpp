#include <bits/stdc++.h>
using namespace std;
int last[45][45][45], pos[45];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        fill(pos + 1, pos + k + 1, 0);
        bool used = false;
        for (int j = 1; j <= k + 1; ++j)
        {
            int c;
            scanf("%d", &c);
            if (used)
                continue;
            if (!pos[c])
                pos[c] = j;
            else
            {
                int x = pos[c];
                if (last[x][j][c])
                {
                    cout << last[x][j][c] << " " << i << " " << x << " " << j << "\n";
                    return 0;
                }
                last[x][j][c] = i;
                used = true;
            }
        }
    }
}
