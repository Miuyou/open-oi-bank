#include <bits/stdc++.h>
using namespace std;

const int N = 16;
int a[N + 1], b[N + 1], pos[N];

int row(int i)
{
    return (i - 1) / 4 + 1;
}

int parity(const int board[])
{
    int sum = 0;
    for (int i = 1; i <= N; ++i)
    {
        if (!board[i])
        {
            sum += row(i);
            continue;
        }
        for (int j = 1; j < i; ++j)
            if (board[j] > board[i])
                ++sum;
    }
    return sum % 2;
}

int main()
{
    for (int i = 1; i <= N; ++i)
        cin >> a[i];
    for (int i = 1; i <= N; ++i)
    {
        cin >> b[i];
        pos[b[i]] = i;
    }
    int start = parity(a), goal = parity(b);
    for (int x = 0; x < N; ++x)
    {
        int p = goal;
        if (x)
        {
            int crossed = abs(pos[x] - pos[0]) - 1;
            int rows = abs(row(pos[x]) - row(pos[0]));
            p = (p + crossed + rows) % 2;
        }
        cout << (p == start) << (x == N - 1 ? '\n' : ' ');
    }
    return 0;
}
