****************************************************************************************** 
Lesson 3: Changing the Time Series 
****************************************************************************************** 

In this third lesson, we will cover how to obtain a specific time series 
of one or more parts from a Quest that tracks many parts.

We assume you have learned how to start a Quest, set the Initial Amounts
of Parts, add the Actions, and to Simulate. 

Our first two Quests had only a few Parts with only a
few Actions. The systems you are interested in will likely have many
Parts with many Actions. While it is extremely important for the
computer to keep track of the Counts of all of the Parts... what about a
situation where our Question is only concerned with Amounts of one
Part?

By default, Evolvix outputs n+1 standard time series plots, 
one for each of the n Parts in the Quest and an
overview plot that displays all the Parts together. This is nice
to get started, but what if a Quest has 600 Parts... and we only need the TimeSeries of
 a single Part? Why generate 601 time series and then search for the one we want?

By defining a **TimeSeries** Query, we can tell Evolvix what specific Part we are interested in. 
This overrides the default to report everything and now only the 
Parts that have a TimeSeries Query
defined will be plotted. 


1. Starting point: Your Quest
------------------------------------------------------------------------------------------

Creating a Quest with user-defined TimeSeries is easy! Here we use the Hare-Lynx 
model that we defined in Lesson 1, but with one additional step: define the TimeSeries.

Refer to Lesson 1 or 2 for definitions of words like Quest, Initial Amount, Action, and Simulate.
Ideally you can use your own Quest to explore the many things you can get out of TimeSeries.

Here is our demo Quest from Lesson 1, with adjustments to the Question we are asking: 

.. parsed-literal::
	**Evolvix Quest** { **Question**: What can we observe about hares and lynx using TimeSeries? } 

	**Initial Amount** of Hares = 27000
	**Initial Amount** of Lynx  = 8500

	**Action** 1 { 1 Hares           ---[ Rate = 1.5      ]---> 2 Hares }
	**Action** 2 { 1 Hares + 1 Lynx  ---[ Rate = 0.000225 ]---> 1 Lynx  }
	**Action** 3 { 1 Lynx  + 1 Hares ---[ Rate = 0.000045 ]---> 2 Lynx  }
	**Action** 4 { 1 Lynx            ---[ Rate = 0.225    ]---> 0 Lynx  }

	**Simulate** deterministically until 10
	
So what can we do with TimeSeries?



2. Define a simple TimeSeries
------------------------------------------------------------------------------------------

Why defining a TimeSeries? Defining a **TimeSeries** allows us to focus our attention on 
those Parts that are stated in the TimeSeries. For Example, here we have the Parts Lynx and Hares 
in our model. If we ran our Quest without stating a
TimeSeries, we would obtain three plots; one for each Part and an Overview.
However, here we first want to focus on Hares.

By defining a TimeSeries for Hares, Evolvix will output a plot only for Hares!
The TimeSeries feature is useful because it
can serve as filter for the plethora of information generated in
Evolvix; it allows us to isolate the information we want to see.

Defining a TimeSeries involves the following steps:

1. Naming the TimeSeries
2. Stating which Part will be plotted
3. Stating the time interval
4. Stating the sensitivity that defines how many values will be reported
5. Additional features we want to include

Let's execute steps 1-4 by defining a TimeSeries for Hares without additional tricks:

.. parsed-literal::
	**TimeSeries** HaresTS { 
		Report Separately the Amount of Part Hares
		From	0   ["years"]
		Until	10  ["years"]
		Report whenever values change by 0.01 [ % Relative Difference ]
	}

We followed the first four steps for this TimeSeries and to state the obvious:

1. The name of the TimeSeries is "HaresTS"
2. This TimeSeries will record only Hares
3. The TimeSeries is from 0-10 years
4. The sensitivity of the TimeSeries is 1%

Let's talk a little bit about TimeSeries sensitivity.

.. parsed-literal::
	Report whenever values change by 0.01 [ % Relative Difference ]
	
By including this sensitivity line, a new point will be plotted only when it differs
from the previous point by the value defined. A new point will be plotted only when it
differs from the previous point by 0.01% or more. Replacing the '0.01'
with another number, such as 0.02, will cause the TimeSeries to plot the next point when
it differs from the previous point by 0.02% or more. 

The sensitivity feature is pretty flexible. There are actually four different modes of 
sensitivity we can use:

1.	[ % Relative Difference ]: new point differs from the old point by defined percent
2.	[ Absolute Difference ]: new point differs from the old point by defined absolute amount
3.	[ Magnitudinal Difference ]: new point differs from the old point by the defined decadic log amount
4.	[ Time ]: a new point is plotted at each interval of defined length

To switch between these different modes of sensitivity, we simply replace the '% Relative
Difference' in the brackets with the name of the mode we want to use. Only one type of
sensitivity can be used per defined TimeSeries. 

For example, if we wanted our TimeSeries to plot a new point whenever it differed from the
previous point by a value of exactly 2 Hares or more, we would use *Absolute Difference*.

.. parsed-literal::
	Report whenever values change by 2 [ Absolute Difference ]
	
The default sensitivity (if none is defined) is *0.05 [ Magnitudinal Difference ]*. See
the supplementary section for a discussion of how this difference (and the others) are 
calculated.
	
Using the Time sensitivity is a bit different. This type of sensitivity plots a new point
whenever the time increases by a pre-defined amount. If we using the following 
sensitivity line:

.. parsed-literal::
	Report whenever values change by 2 [ Time ]
	
A point would be plotted exactly every 2 time units. Points would be plotted at 0, 2, 4, 6,
etc.

There are additional features that we can include in our user-defined TimeSeries. We can
set ranges of values that we want to ignore.

If we are not interested in values below a certain threshold (ex: 50 Hares), 
we could include a line in our TimeSeries to indicate this:

.. parsed-literal::
	Ignore values below 50
	
Likewise, we could also indicate that we are not interested in values above a certain 
threshold (ex: 20000 Hares):

.. parsed-literal::
	Ignore values above 20000
	
Finally, we could include both of these lines together to indicate that we are only 
interested in the Hares data between 50-20000 Hares.

.. parsed-literal::
	Ignore values below 50
	Ignore values above 20000
	
There are two other cool features to discuss about TimeSeries. We can use TimeSeries to
tell us the exact time our Part was at a specific Amount (or Amounts) and we can use 
TimeSeries to tell us the exact Amount of our Part at a specific time.

If we were interested in the Times at which the Amount of Hares reached 10000 and 150000, 
we would include the following line:

.. parsed-literal::
	Report times when crossing values 10000, 15000
	
Inclusion of this line would plot at point whenever the Amount of Hares reached exactly
10000 or 15000. Likewise, if we wanted to plot a point at exactly 5 years, 
we would include the following line:

.. parsed-literal::
	Report values when crossing times 5
	
Including this line would plot a point that would tell us the exact Amount of Hares 
at time 5. **This is the exact answer to our Question**. 

Now that we've discussed these additional features of TimeSeries, let's edit our
TimeSeries HaresTS by adding some of them!

.. parsed-literal::
	**TimeSeries** HaresTS { Does {
		Report Separately the Amount of Part Hares
		From	0
		Until	6
		Ignore values below 50
		Ignore values above 20000
		Report whenever values change by 0.01 [ % Relative Difference ]
		Report times when crossing values 10000
		Report values when crossing times 1, 2, 3, 4, 5
	}
	
Let's summarize the information of this TimeSeries:

- This TimeSeries is named HaresTS
- It records only the Amount of Hares
- It plots points for time = 0 to time = 6
- It ignores Amounts of Hares below 50
- It ignores Amounts of Hares above 20000
- It plots a new point only when it differs from the latest point by 1%
- It plots a point whenever the Amount of Hares is exactly 10000
- It plots a point when the time is exactly 1, 2, 3, 4, and 5

This information is sufficient to answer our Question. So let's include this TimeSeries
in our Quest... now it's complete!

**Important:** Evolvix is still undergoing active development. If you decide to include
any of the additional features, it is important to include them *EXACTLY* in the order
shown above. Some combinations and orderings might not work. This will be resolved in
later versions. 

Summary
------------------------------------------------------------------------------------------

Here we used the simple model of Lesson 1 to introduce user-defined TimeSeries. 
This TimeSeries allows us to isolate a specific piece
of information we want from the Quest, excluding all other irrelevant information (such as
Lynx data). This allows us to focus on the data we need to answer our Question.

Here is the complete **Quest**:

.. parsed-literal::
	**Evolvix Quest** { **Question**: What can we observe about hares and lynx using TimeSeries? } 

	**Initial Amount** of Hares = 27000
	**Initial Amount** of Lynx  = 8500

	**Action** 1 { 1 Hares           ---[ Rate = 1.5      ]---> 2 Hares }
	**Action** 2 { 1 Hares + 1 Lynx  ---[ Rate = 0.000225 ]---> 1 Lynx  }
	**Action** 3 { 1 Lynx  + 1 Hares ---[ Rate = 0.000045 ]---> 2 Lynx  }
	**Action** 4 { 1 Lynx            ---[ Rate = 0.225    ]---> 0 Lynx  }

	**Simulate** deterministically until 10
	
	**TimeSeries** HaresTS {  
		Report Separately the Amount of Part Hares
		From	0
		Until	6
		Ignore values below 50
		Ignore values above 20000
		Report whenever values change by 0.01 [ % Relative Difference ]
		Report times when crossing values 10000
		Report values when crossing times 1, 2, 3, 4, 5
	}

Supplementary Info
------------------------------------------------------------------------------------------

There are four sensitivity types that can be defined for TimeSeries:

1.	[ % Relative Difference ]: new point differs from the old point by defined percent
2.	[ Absolute Difference ]: new point differs from the old point by defined absolute amount
3.	[ Magnitudinal Difference ]: decadic log of new point and old point 
4.	[ Time ]: a new point is plotted at each interval of defined length

What's actually going on here? 

For **[ % Relative Difference ]**, a new point is plotted when it differs from the old 
point by the defined percent. If we used a 0.01 [ % Relative Difference ] sensitivity,
a new point would be plotted when it is 1% greater or smaller than the old point. 
Hence, only when

.. math::
	NewAmount \geq 1.01 * OldAmount
	
will a new point be plotted. 

For **[ Absolute Difference ]**, a new point is plotted when it differs from the old point
by an absolute amount. If we used a sensitivity of 5 [ Absolute Difference], a new point 
would be plotted when it is 5 or more greater or smaller than the old point. Hence, only when

.. math::
	NewAmount \geq 5 + OldAmount
	
will a new point be plotted.

Using a 0.05 **[ Magnitudinal 
Difference ]** sensitivity means that a new point is plotted when the decadic logarithm of the
ratio of the new point and old point is 0.05 or greater. Hence, only when

.. math::
	\log{\frac{NewPoint}{OldPoint}} \geq 0.05
	
will a new point be plotted.
