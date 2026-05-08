/*
The Goal: Given an array of integers nums and an integer target, return indices of the two numbers such that they add up to target. You may assume that each input would have exactly one solution, and you may not use the same element twice.
*/

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */

#include <stdio.h>
#include <stdlib.h>

int *twoSum(int *nums, int numsSize, int target, int *returnSize)
{
    int *result = (int *)malloc(2 * sizeof(int));

    for (int i = 0; i < numsSize; i++)
    {
        for (int j = i + 1; j < numsSize; j++)
        {
            if (nums[i] + nums[j] == target)
            {
                result[0] = i;
                result[1] = j;
                *returnSize = 2;
                return result;
            }
        }
    }

    *returnSize = 0;
    return NULL;
}

//

int compare(const void *a, const void *b)
{
    return (*(int *)a - *(int *)b);
}

int **twoSumAllUnique(int *nums, int numsSize, int target, int *returnSize, int **returnColumnSizes)
{
    // 1. 预处理：排序
    qsort(nums, numsSize, sizeof(int), compare);

    // 2. 准备容器：假设最多有 numsSize 组解（动态调整更专业）
    int **res = (int **)malloc(numsSize * sizeof(int *));
    *returnColumnSizes = (int *)malloc(numsSize * sizeof(int));
    int count = 0;

    int left = 0, right = numsSize - 1;

    while (left < right)
    {
        int sum = nums[left] + nums[right];

        if (sum == target)
        {
            // 记录解
            res[count] = (int *)malloc(2 * sizeof(int));
            res[count][0] = nums[left];
            res[count][1] = nums[right];
            (*returnColumnSizes)[count] = 2;
            count++;

            // 跳过重复的左数值
            while (left < right && nums[left] == nums[left + 1])
                left++;
            // 跳过重复的右数值
            while (left < right && nums[right] == nums[right - 1])
                right--;

            // 找到一组解后，指针继续向中间靠拢
            left++;
            right--;
        }
        else if (sum < target)
        {
            left++;
        }
        else
        {
            right--;
        }
    }

    *returnSize = count;
    return res;
}