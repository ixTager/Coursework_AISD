#pragma once

#include "DynamicArray.h"
#include "Nodes.h"

class MergeSort {
private:
    static bool lessEdge(const Edge& first, const Edge& second) {
        if (first.weight != second.weight) {
            return first.weight < second.weight;
        }

        if (first.indexVertexFrom != second.indexVertexFrom) {
            return first.indexVertexFrom < second.indexVertexFrom;
        }

        return first.indexVertexTo < second.indexVertexTo;
    }

    static void merge(DynamicArray<Edge>& list, DynamicArray<Edge>& temp, int start, int mid, int end) {
        int left = start;
        int right = mid + 1;

        int current = start;

        while (left <= mid && right <= end) {
            if (!lessEdge(list.get(right), list.get(left))) {
                temp.set(current, list.get(left));
                left++;
            }
            else {
                temp.set(current, list.get(right));
                right++;
            }

            current++;
        }

        while (left <= mid) {
            temp.set(current, list.get(left));
            left++;
            current++;
        }

        while (right <= end) {
            temp.set(current, list.get(right));
            right++;
            current++;
        }

        for (int i = start; i <= end; i++) {
            list.set(i, temp.get(i));
        }
    }

    static void sort(DynamicArray<Edge>& list, DynamicArray<Edge>& temp, int start, int end) {
        if (start >= end) {
            return;
        }

        int mid = start + (end - start) / 2;

        sort(list, temp, start, mid);
        sort(list, temp, mid + 1, end);

        merge(list, temp, start, mid, end);
    }

public:
    static void sort(DynamicArray<Edge>& list) {
        int n = list.size();

        if (n <= 1) {
            return;
        }

        DynamicArray<Edge> temp;

        Edge emptyEdge = { 0, 0, 0 };

        for (int i = 0; i < n; i++) {
            temp.pushBack(emptyEdge);
        }

        sort(list, temp, 0, n - 1);
    }
};
