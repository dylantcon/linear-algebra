#include <cstddef>
#include <cmath>

/* container.h */

/* The header file for the base
 * Container namespace. A concrete
 * Container class does not exist,
 * so this file will contain struct
 * definitions and other such items
 * that are commonly needed by the
 * child namespaces within Container
 **/

#ifndef __CONTAINERS_H
#define __CONTAINERS_H
namespace Containers
{

  /*
   * int *pars: A pointer to the list of partition locations.
   * int count: The number of partition locations in the list.
   */
  struct PartitionList
  {
    int *pars;
    size_t count;
    size_t size;

    PartitionList()
    {
      size = count = 0;
      pars = nullptr;
    }

    PartitionList(int *p, size_t sz, size_t cnt)
    {
      size = sz;
      count = cnt;
      pars = p;
    }

    ~PartitionList()
    {
      delete []pars;
      pars = nullptr;
      count = 0;
      size = 0;
    }

    PartitionList(const PartitionList &pl)
    {
      size = pl.size;
      count = pl.count;
      pars = new int[size];

      for (size_t i = 0; i < count; i++)
        pars[i] = pl.pars[i];
    }

    PartitionList &operator=(const PartitionList &pl)
    {
      if (this == &pl)
        return *this;

      delete []pars;

      size = pl.size;
      count = pl.count;
      pars = new int[size];

      for (size_t i = 0; i < count; i++)
        pars[i] = pl.pars[i];

      return *this;
    }

    // partitions can't exist @ edges, & the values in the list are to consist
    // only of the indices of matrix or vector entries which have a partition
    // preceding them. for example, '1' indicates a partition between 0 and 1.
    void addPartition(int parIdx, int upBound, int loBound)
    {
      // check position validity
      if (parIdx <= loBound || parIdx >= upBound)
        return;

      // does it already exist?
      for (size_t i = 0; i < count; i++)
      {
        if (parIdx == par[i])
          return;
      }

      // if not, make room for it and store
      resize();
      pars[++count] = parIdx;

      // do we need to sort?
      if (count > 1 && pars[count] > pars[count - 1])
        sort(pars, 0, count);
    }

    void removePartition(int parIdx, int upBound, int loBound)
    {
      if (parIdx <= loBound || parIdx >= upBound)
        return;

      for (size_t i = 0; i < count; i++)
      {
        if (par[i] == parIdx)
        {
          for (size_t j = i; j < count - 1; j++)
          {
            par[j] = par[j + 1];
          }
          par[--count] = -1;
          resize();
          return;
        }
      }
    }

    void resize()
    {
      int sizeDelta = (int)log2(size + 2);
      bool shrink = count < size - sizeDelta;
      bool grow = count + 1 > size;

      if (grow || shrink)
      {
        sizeDelta = shrink ? -sizeDelta : +sizeDelta;
        PartitionList buf = PartitionList(*this);

        delete []pars;
        size += sizeDelta;
        pars = new int[size];

        for (size_t i = 0; i < buf.count; i++)
          pars[i] = buf.pars[i];
      }
    }

    int getFirstPartition()
    {
      return pars != nullptr ? pars[0] : -1;
    }

    int getLastPartition()
    {
      return pars != nullptr ? pars[count - 1];
    }

    static void sort(int *array, size_t lo, size_t hi)
    {
      if (lo < hi)
      {
        size_t mid = lo + (hi - 1) / 2;

        sort(array, lo, mid);
        sort(array, mid, hi);

        merge(array, lo, mid, hi);
      }
    }

    static void merge(int *arr, size_t lo, size_t mid, size_t hi)
    {
      size_t lSubArrSz = mid - lo + 1, rSubArrSz = hi - mid;
      int L[lSubArrSz], R[rSubArrSz];

      for (size_t i = 0; i < lSubArrSz; i++) L[i] = arr[lo + i];
      for (size_t j = 0; j < rSubArrSz; j++) R[j] = arr[mid + 1 + j];

      size_t i = 0, j = 0, k = lo;
      while (i < lSubArrSz && j < rSubArrSz)
      {
        if (L[i] <= R[j])
          arr[k++] = L[i++];
        else
          arr[k++] = R[j++];
      }

      while (i < lSubArrSz)
        arr[k++] = L[i++];
      while (k < rSubArrSz)
        arr[k++] = R[j++];
    }
  };

}
#endif
