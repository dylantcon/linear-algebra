#include <iosfwd>
#include <vector>
#include "container.h"

#ifndef __VECTOR_H
#define __VECTOR_H
namespace Containers::Vector
{
  class Vector
  {
    public:
      // i wanted my own for maximum practice
      Vector();
      explicit Vector(size_t m);
      Vector(std::vector<double> stdvec);
      Vector(double *ents, size_t nEnts);

      // the rule of 3
      ~Vector();
      Vector(const Vector &vec);
      Vector &operator=(const Vector &rhs);

      // compound assignment among vectors
      Vector &operator+=(const Vector &rhs);
      Vector &operator-=(const Vector &rhs);

      // scalar multiplication compound assignment operator
      Vector &operator*=(double scalar);

      friend std::ostream &operator<<(std::ostream &os, const Vector &v);
      friend std::istream &operator>>(std::istream &is, Vector &v);

      // vector-vector arithmetic operator overloads
      friend Vector operator+(Vector lhs, const Vector &rhs);
      friend Vector operator-(Vector lhs, const Vector &rhs);

      // scalar-vector and vector-scalar multiplication operator overloads
      friend Vector operator*(Vector lhs, double rhs);
      friend Vector operator*(double lhs, Vector rhs);

      bool isLinearlyIndependentFrom(Vector vec);
      static bool isLinearlyIndependentSet(std::vector<Vector> vecs);

      int getMaxElement();
      int getMinElement();

      void appendEntry(double entry);
      void removeEntryAtIdx(int idx);
      void resize(size_t oldSz, size_t newSz);

      bool arithmeticallyCompatibleWith(Vector vec);

      static Vector getRandom(size_t nEnts);
      static Vector getZeroVector(size_t nEnts);

    private:
      size_t nEntries;
      size_t size;
      double *entries;
  }
}
#endif
