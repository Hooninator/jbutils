#ifndef MATRIX_H
#define MATRIX_H

#include "common.h"
#include "types.h"

namespace jbutils
{


/*/////////////////////
 * ROW MAJOR ACCESSOR
 *////////////////////

struct RowMajor
{
    u64 m;
    u64 n;


    template <typename F, typename T>
    void foreach(F&& f, T * buf)
    {
        for (u64 i=0; i<m; i++)
        {
            for (u64 j=0; j<n; j++)
            {
                f(i,j,buf[idx_1d(i,j)]);
            }
        }
    }


    inline u64 idx_1d(const u64 i, const u64 j)
    {
        return i * n + j;
    }


    inline std::string name()
    {
        return "Row Major";
    }

};



/*/////////////////////
 * COL MAJOR ACCESSOR
 *////////////////////

struct ColMajor
{
    u64 m;
    u64 n;

    template <typename F, typename T>
    void foreach(F&& f, T * buf)
    {
        for (u64 j=0; j<n; j++)
        {
            for (u64 i=0; i<m; i++)
            {
                f(i,j,buf[idx_1d(i,j)]);
            }
        }
    }


    inline u64 idx_1d(const u64 i, const u64 j)
    {
        return i + j * m;
    }


    inline std::string name()
    {
        return "Col Major";
    }

};



/*/////////////////////
 * MAIN MATRIX STRUCT
 *////////////////////

template <typename T, typename Order>
struct Matrix
{
    /*/////////////////////
     * DATA MEMBERS
     *////////////////////

    u64 m;
    u64 n;
    T * buf;
    Order order;



    /*/////////////////////
     * CONSTRUCTORS 
     *////////////////////

    Matrix(const u64 m, const u64 n):
        m(m), n(n), order{m,n}
    {
        buf = new T[m*n]{};
    }


    Matrix(T * buf, const u64 m, const u64 n):
        buf(buf), m(m), n(n), order{m,n}
    {}



    /*/////////////////////
     * MODIFIERS
     *////////////////////

    inline void fill(const T val)
    {
        std::fill(buf, buf + m*n, val);
    }


    inline void copy(const T * _buf)
    {
        std::copy(_buf, _buf + m*n, buf);
    }



    /*/////////////////////
     * INDEXING
     *////////////////////

    inline u64 idx_1d(const u64 i, const u64 j)
    {
        return order.idx_1d(i,j);
    }


    inline T& at(const u64 i, const u64 j)
    {
        return buf[idx_1d(i,j)];
    }


    T& operator[](u64 idx)
    {
        return buf[idx];
    }



    /*/////////////////////
     * IO
     *////////////////////

    void print()
    {
        std::cout<<order.name()<<std::endl;
        auto p = [](u64 i, u64 j, T val) { std::cout<<"("<<i<<","<<j<<"): "<<val<<std::endl; };
        order.foreach(p, buf);
    }


    void write(std::ofstream& ofs)
    {
        ofs<<order.name()<<std::endl;
        auto p = [&](u64 i, u64 j, T val) { ofs<<"("<<i<<","<<j<<"): "<<val<<std::endl; };
        order.foreach(p, buf);
    }


    /*/////////////////////
     * DESTRUCTORS 
     *////////////////////

    void destroy()
    {
        delete[] buf;
    }


};



/*/////////////////////
 * WRAPPERS 
 *////////////////////
//TODO: BLAS wrappers etc.



} //jbutils


#endif
