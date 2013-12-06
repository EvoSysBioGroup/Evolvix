***********************************************
Lesson 3: Changing the Time Series 
***********************************************

In this third lesson, we will cover:

- How to obtain a specific time series from a Quest 
- A review of how to construct a Quest
 
In the first two lessons, we have covered very simple biological
systems. We have learned how to start a Quest, set the Initial Amounts
of Parts, add the Actions, and
enter Simulations. Our first two Quests had only a few Parts with only a
few Actions. The systems you are interested in will likely have many
Parts with many Actions. While it is extremely important for the
computer to keep track of the Counts of all of the Parts... what about a
situation where our Question is only concerned with the Count of one
Part?

By default, Evolvix outputs n+1 plots, one for each of the n Parts in the Quest and an
overview plot that displays all the Parts together. This is a nice
feature, but what if we had a Quest with 600 Parts... and a Question
that was only concerned with a single Part? It would seem a little
excessive to generate 601 time series.

By defining a **TimeSeries**, we can tell Evolvix that we are only
interested in a specific Part. Only the Parts that have TimeSeries
defined will be plotted. By defining a single TimeSeries for a single in a 600
Part Quest, Evolvix would generate a plot only for that 1 Part. 

Creating a Quest with user-defined TimeSeries is easy! We follow the same procedure as our
first two Quests with one additional step: define the TimeSeries.


1.	Define the Quest and Question
2.	Define the Initial Amounts of the Parts
3.	Define the Actions
4.	Define the Simulation 
5.	Define the TimeSeries

We will use the Hare-Lynx Quest from lesson one as a basis for this Quest. We will follow
the exact same procedures for steps 1-4, so refer to the first two lessons if you need
a refresher on how to define Quests, Initial Amounts, Actions, and Simulations.

1. Define the Quest and Question
--------------------------------

In this Quest, we will only be interested in the Hares. So we will change our question
accordingly to reflect this fact. 

.. parsed-literal::
	**Evolvix Quest** { **Question**: How many *hares* will there be in five years? } 

2. Define the Initial Amounts of the Parts
------------------------------------------

We want to use this exact same system as in Lesson 1. So we need to include the same
Initial Amounts of the Parts. Nothing is changed here.

.. parsed-literal::
	**Initial Amount** of Hares = 27000
	**Initial Amount** of Lynx = 8500


3. Define the Actions
---------------------

We want to use this exact same system as in Lesson 1. So we need to include the same
Actions; same stoichiometry and same rates. Nothing is changed here.

.. parsed-literal::
	**Action** Hares_Breeding { 1 Hares ---[ Rate = 1.5 ]---> 2 Hares }
	**Action** Lynx_Eating { 1 Hares + 1 Lynx ---[ Rate = 0.000225 ]---> 1 Lynx }
	**Action** Lynx_Breeding { 1 Lynx + 1 Hares ---[ Rate = 0.000045 ]---> 2 Lynx }
	**Action** Lynx_Dying { 1 Lynx ---[ Rate = 0.225]---> 0 Lynx }

4. Define the Simulation
------------------------

We're using the same system as lesson 1... and the same simulation. Nothing is changed
here.

.. parsed-literal::
	**Simulate** deterministically until 10
	
Our Quest is identical to the Quest in Lesson One, except we changed our Question to
reflect that we are only interested in Hares. Now we can move on to defining the 
TimeSeries. 

5. Define the TimeSeries
------------------------

As stated in the introduction, defining a **TimeSeries** allows us to
obtain time series only for the Part stated in the TimeSeries. In this
lesson, we have two Parts. If we ran our Quest without stating a
TimeSeries, we would obtain three plots; one for each Part and an Overview.
However, our Question is only concerned with the Part Hares.

By defining a TimeSeries for Hares, Evolvix will output a plot only for Hares!
The TimeSeries feature is useful because they
can serve as filters for the plethora of information generated in
Evolvix; they allow us to isolate the information we want to see.

Defining a TimeSeries involves the following steps:

1. Naming the TimeSeries
2. Stating which Part will be plotted
3. Stating the time interval
4. Stating the sensitivity
5. Stating any additional features we want to include

Let's execute these steps by defining a TimeSeries for Hares:

.. parsed-literal::
	**TimeSeries** HaresTS { Does {
		Record Separately the Amount of Part Hares
		From	0
		Until	10
		Report whenever values change by 0.01 [ % Relative Difference ]
	}

We followed the first four steps for this TimeSeries; we didn't include any additional
features. 

1. The name of the TimeSeries is "HaresTS"
2. This TimeSeries will plot only Hares
3. The TimeSeries is from 0-10 years
4. The sensitivity of the TimeSeries is 1%

Let's talk a little bit about TimeSeries sensitivity.

.. parsed-literal::
	Report whenever values change by 0.01 [ % Relative Difference ]
	
By including this sensitivity line, a new point will be plotted only when it differs
from the previous point by the value defined. A new point will be plotted only when it
differs from the previous point by 1% or more. Replacing the '0.01'
with another number, such as 0.02, will cause the TimeSeries to plot the next point when
it differs from the previous point by 2% or more. 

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
		Record Separately the Amount of Part Hares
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
-------

In this third lesson, we used the exact Quest from lesson 1 with one key difference: we
included a user-defined TimeSeries. This TimeSeries allows us to isolate specific piece
of information we want from the Quest, ignoring all the extraneous information (such as
Lynx data) that we do not need to answer our Question.

Our Question was "how many Hares are there after 5 years". We defined a TimeSeries that
would give us exactly that information.

1.	Define the Quest and Question
2.	Define the Initial Amounts of the Parts
3.	Define the Actions
4.	Define the Simulation 
5.	Define the TimeSeries

Step one asks what we want to know about our biological system. Steps
two and three convert that system into a usable format. Step four
simulates the system to get us the information we want to know. Step five isolates that 
information from the plethora of data that is generated from the simulation.

Let's look at the complete **Quest**:

.. parsed-literal::
	**Evolvix Quest** { **Question**: How many hares and lynx will there be in five years? }
	**Initial Amount** of Hares = 27000
	**Initial Amount** of Lynx = 8500
	**Action** Hares_Breeding { 1 Hares ---[ Rate = 1.5 ]---> 2 Hares }
	**Action** Lynx_Eating { 1 Hares + 1 Lynx ---[ Rate = 0.000225 ]---> 1 Lynx }
	**Action** Lynx_Breeding { 1 Lynx + 1 Hares ---[ Rate = 0.000045 ]---> 2 Lynx }
	**Action** Lynx_Dying { 1 Lynx ---[ Rate = 0.225]---> 0 Lynx }
	**Simulate** deterministically until 10
	**TimeSeries** HaresTS { Does {
		Record Separately the Amount of Part Hares
		From	0
		Until	6
		Ignore values below 50
		Ignore values above 20000
		Report whenever values change by 0.01 [ % Relative Difference ]
		Report times when crossing values 10000
		Report values when crossing times 1, 2, 3, 4, 5
	}

Supplementary Info
------------------

There are four sensitivity types that can be defined for TimeSeries:

1.	[ % Relative Difference ]: new point differs from the old point by defined percent
2.	[ Absolute Difference ]: new point differs from the old point by defined absolute amount
3.	[ Magnitudinal Difference ]: decadic log of new point and old point 
4.	[ Time ]: a new point is plotted at each interval of defined length

What's actually going on here? 

For **[ % Relative Difference ]**, a new point is plotted when it differs from the old 
point by the defined percent. If we used a 0.01 [ % Relative Difference ] sensitivity,
a new point would be plotted when it is 1% greater than the old point. Hence, only when

.. math::
	NewAmount \geq 1.01 * OldAmount
	
will a new point be plotted. 

For **[ Absolute Difference ]**, a new point is plotted when it differs from the old point
by an absolute amount. If we used a 5 [ Absolute Difference] sensitivity, a new point 
would be plotted when it is 5 or more greater than the old point. Hence, only when

.. math::
	NewAmount \geq 5 + OldAmount
	
will a new point be plotted.

Using a 0.05 **[ Magnitudinal 
Difference ]** sensitivity means that a new point is plotted when the decadic logarithm of the
ratio of the new point and old point is 0.05 or greater. Hence, only when

.. math::
	\log{\frac{NewPoint}{OldPoint}} \geq 0.05
	
will a new point be plotted.
