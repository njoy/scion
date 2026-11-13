#ifndef NJOY_SCION_MATH_LINEARLINEARTABLEFUNCTION
#define NJOY_SCION_MATH_LINEARLINEARTABLEFUNCTION

// system includes
#include <vector>

// other includes
#include "scion/interpolation/LinearLinear.hpp"
#include "scion/math/SingleTableFunctionBase.hpp"

namespace njoy {
namespace scion {
namespace math {

  /**
   *  @class
   *  @brief Tabulated x,f(y) data with linear-linear interpolation (f(y) is linear in x)
   *
   *  The LinearLinearTableFunction is templatised on the actual x, y and z types, the function
   *  type F and the container type used for the x values and the functions. This allows us to
   *  use something like utility::IteratorView instead of std::vector.
   */
  template < typename X, typename F,
             typename XContainer = std::vector< X >,
             typename FContainer = std::vector< F > >
  class LinearLinearTableFunction :
    public SingleTableFunctionBase< LinearLinearTableFunction< X, F, XContainer, FContainer >,
                                    interpolation::LinearLinear, X, F, XContainer, FContainer > {

    /* friend declarations */

    friend class SingleTableFunctionBase< LinearLinearTableFunction< X, F, XContainer, FContainer >,
                                          interpolation::LinearLinear, X, F, XContainer, FContainer >;

    /* type aliases */

    using Parent = SingleTableFunctionBase< LinearLinearTableFunction< X, F, XContainer, FContainer >,
                                            interpolation::LinearLinear, X, F, XContainer, FContainer >;

    /* fields */

    /* auxiliary function */

    /* interface implementation functions - inherited from the parent class */

    using Parent::interpolate;

  public:

    /* type aliases */

    using typename Parent::InterpolatorType;

    /* constructor */

    LinearLinearTableFunction( const LinearLinearTableFunction& ) = default;
    LinearLinearTableFunction( LinearLinearTableFunction&& ) = default;

    LinearLinearTableFunction& operator=( const LinearLinearTableFunction& ) = default;
    LinearLinearTableFunction& operator=( LinearLinearTableFunction&& ) = default;

    /**
     *  @brief Constructor
     *
     *  @param x        the x values of the tabulated data
     *  @param f        the f(y) functions of the tabulated data
     *  @param verify   flag to indicate whether or not to perform verification tests (default true)
     */
    LinearLinearTableFunction( XContainer x, FContainer f, bool verify = true ) :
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
