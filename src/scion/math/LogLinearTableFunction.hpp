#ifndef NJOY_SCION_MATH_LOGLINEARTABLEFUNCTION
#define NJOY_SCION_MATH_LOGLINEARTABLEFUNCTION

// system includes
#include <vector>

// other includes
#include "scion/interpolation/LogarithmicLinear.hpp"
#include "scion/math/SingleTableFunctionBase.hpp"

namespace njoy {
namespace scion {
namespace math {

  /**
   *  @class
   *  @brief Tabulated x,f(y) data with log-linear interpolation (ln(f(y)) is linear in x)
   *
   *  The LogLinearTableFunction is templatised on the actual x, y and z types, the function
   *  type F and the container type used for the x values and the functions. This allows us to
   *  use something like utility::IteratorView instead of std::vector.
   */
  template < typename X, typename F,
             typename XContainer = std::vector< X >,
             typename FContainer = std::vector< F > >
  class LogLinearTableFunction :
    public SingleTableFunctionBase< LogLinearTableFunction< X, F, XContainer, FContainer >,
                                    interpolation::LogarithmicLinear, X, F, XContainer, FContainer > {

    /* friend declarations */

    friend class SingleTableFunctionBase< LogLinearTableFunction< X, F, XContainer, FContainer >,
                                          interpolation::LogarithmicLinear, X, F, XContainer, FContainer >;

    /* type aliases */

    using Parent = SingleTableFunctionBase< LogLinearTableFunction< X, F, XContainer, FContainer >,
                                            interpolation::LogarithmicLinear, X, F, XContainer, FContainer >;

    /* fields */

    /* auxiliary function */

    /* interface implementation functions - inherited from the parent class */

    using Parent::interpolate;

  public:

    /* type aliases */

    using typename Parent::InterpolatorType;

    /* constructor */

    LogLinearTableFunction( const LogLinearTableFunction& ) = default;
    LogLinearTableFunction( LogLinearTableFunction&& ) = default;

    LogLinearTableFunction& operator=( const LogLinearTableFunction& ) = default;
    LogLinearTableFunction& operator=( LogLinearTableFunction&& ) = default;

    /**
     *  @brief Constructor
     *
     *  @param x        the x values of the tabulated data
     *  @param f        the f(y) functions of the tabulated data
     *  @param verify   flag to indicate whether or not to perform verification tests (default true)
     */
    LogLinearTableFunction( XContainer x, FContainer f, bool verify = true ) :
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
