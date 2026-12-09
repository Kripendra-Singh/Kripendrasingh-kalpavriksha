
#define MAX 1000000
#define INF 1000000

int dp[MAX + 1];

int downToZero(int n)
{
    static int initialized = 0;

    if (!initialized)
    {
        int i, j;

        for (i = 0; i <= MAX; i++)
        {
            dp[i] = INF;
        }

        dp[0] = 0;

        for (i = 0; i <= MAX; i++)
        {
            // Decrease N by 1
            if (i + 1 <= MAX && dp[i + 1] > dp[i] + 1)
            {
                dp[i + 1] = dp[i] + 1;
            }

            // Replace N with max(a, b)
            for (j = 2; j <= i && i * j <= MAX; j++)
            {
                if (dp[i * j] > dp[i] + 1)
                {
                    dp[i * j] = dp[i] + 1;
                }
            }
        }

        initialized = 1;
    }

    return dp[n];
}
