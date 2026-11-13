#ifndef NJOY_SCION_MATH_LINEARLOGTABLEFUNCTION
#define NJOY_SCION_MATH_LINEARLOGTABLEFUNCTION

// system includes
#include <vector>

// other includes
#include "scion/interpolation/LinearLogarithmic.hpp"
#include "scion/math/SingleTableFunctionBase.hpp"

namespace njoy {
namespace scion {
namespace math {

  /**
   *  @class
   *  @brief Tabulated x,f(y) data with linear-log interpolation (f(y) is linear in ln(x))
   *
   *  The LinearLogTableFunction is templatised on the actual x, y and z types, the function
   *  type F and the container type used for the x values and the functions. This allows us to
   *  use something like utility::IteratorView instead of std::vector.
   */
  template < typename X, typename F,
             typename XContainer = std::vector< X >,
             typename FContainer = std::vector< F > >
  class LinearLogTableFunction :
    public SingleTableFunctionBase< LinearLogTableFunction< X, F, XContainer, FContainer >,
                                    interpolation::LinearLogarithmic, X, F, XContainer, FContainer > {

    /* friend declarations */

    friend class SingleTableFunctionBase< LinearLogTableFunction< X, F, XContainer, FContainer >,
                                          interpolation::LinearLogarithmic, X, F, XContainer, FContainer >;

    /* type aliases */

    using Parent = SingleTableFunctionBase< LinearLogTableFunction< X, F, XContainer, FContainer >,
                                            interpolation::LinearLogarithmic, X, F, XContainer, FContainer >;

    /* fields */

    /* auxiliary function */

    /* interface implementation functions - inherited from the parent class */

    using Parent::interpolate;

  public:

    /* type aliases */

    using typename Parent::InterpolatorType;

    /* constructor */

    LinearLogTableFunction( const LinearLogTableFunction& ) = default;
    LinearLogTableFunction( LinearLogTableFunction&& ) = default;

    LinearLogTableFunction& operator=( const LinearLogTableFunction& ) = default;
    LinearLogTableFunction& operator=( LinearLogTableFunction&& ) = default;

    /**
     *  @brief Constructor
     *
     *  @param x        the x values of the tabulated data
     *  @param f        the f(y) functions of the tabulated data
     *  @param verify   flag to indicate whether or not to perform verification tests (default true)
     */
    LinearLogTableFunction( XContainer x, FContainer f, bool verify = true ) :
      Parent( std::move( x ), std::move( f ), verify ) {}

    /* methods */

    using Parent::interpolation;
    using Parent::x;
    using Parent::f;
    using Parent::numberPoints;
    using Parent::operator();
  };

} // math namespace
} // scion namespace
} // njoy namespace

#endif
