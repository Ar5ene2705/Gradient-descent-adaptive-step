# gradient-descent-adaptive-step
Fork of gradient-descent-project, the intermediate project for the Software Engineering course.

## Explanation
This fork uses an adaptive step instead of a constant one, reducing expected output time by quite some time (multiple orders of magnitude in some functions).  
The adaptive step checks if the step becomes acceptable by halving it until it becomes small enough.  
The "small enough" part is calculated using the Armijo Condition, c * step * (||Gradient||)^2, with c = 10^-4.

## Contributions
This fork was curated entirely by me, while the base project (the one with the constant step) was a shared effort with [Fed55-55](https://github.com/Fed55-55) and [frmanna](https://github.com/frmanna)