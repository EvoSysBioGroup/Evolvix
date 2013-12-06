************************************
Lesson 1: Predator-Prey Mass-Action
************************************

In this first lesson, we will cover:

 - An introduction to Evolvix and mathematical modeling
 - How to convert your biological systems into Evolvix code
 - How to use Evolvix to obtain information about your system
 
A quest is a pursuit made in order to obtain something. Creating an
Evolvix Quest allows us to obtain information about a biological system
by simulating it to answer a Question.

Mathematical modeling is a description of a system using mathematical
language. Evolvix allows you to easily convert your own systems into
mathematical models. An important practice in mathematical modeling is
to keep your Question in mind when constructing a model, otherwise we
risk creating a model that will not show realistic results. Our Question
is what we seek to know about your system.

In this tutorial, we create an Evolvix Quest to answer a Question about
a predator-prey system. Our system consists of Snowshoe Hares (the prey)
and Canada Lynx (the predators).

The steps we will follow to create our Quest will be:

1.	Define the Quest and Question
2.	Define the Initial Amounts of the Parts
3.	Define the Actions
4.	Define the Simulation 

Let's make a Quest!

1. Define the Quest and Question
--------------------------------

The first step is to define our Quest and Question. In this example, we
want to know how many hares and lynx there will be after five years of
running the system. Let's begin by defining an **Evolvix Quest** and
documenting our **Question**: 

.. parsed-literal::
	**Evolvix Quest** { **Question**: How many hares and lynx will there be in five years? } 


Now that we have begun our Quest and asked our Question, we are ready to
describe our system.

2. Define the Initial Amounts of the Parts
------------------------------------------

A model in Evolvix consists of Parts and Actions. **Parts** are the
elements of your system. In our system there are two Parts: Hares and
Lynx. **Actions** are the events within the system that change the
Amounts of your Parts. We will discuss Actions in the next section.

Our Question is asking about the Amount of Hares and Lynx that there
will be in five years. To obtain this information, we first need to
state how many Hares and Lynx there are now. Let’s progress our Quest by
defining the **Initial Amount** of the **Parts**. This is the number of
Hares and Lynx there are right now (year 0):

.. parsed-literal::
	**Initial Amount** of Hares = 27000
	**Initial Amount** of Lynx = 8500
	
These lines state that the system (at year 0) consists of 27000 Hares
and 8500 Lynx. It's important to note that Hares and Lynx are
capitalized. Evolvix is case-sensitive: if we capitalize a Part name
when setting its Initial Amount, we must always capitalize it.

Now that we've defined the Initial Amounts, we can move on to describe
the events that change these Amounts: the Actions. 

3. Define the Actions
---------------------

The Amounts of Hares and Lynx present in the system are constantly
changing. In Evolvix, we use **Actions** to represent these changes.
Every Action has a Rate: the speed at which these changes occur.  Our
system consists of four Actions and we will cover each of them in detail.

To define an Action you need to include:

- The name of the Action
- The input Part(s)
- The output Part(s)
- The rate of the Action within an arrow

This information translates into the following syntax:

.. parsed-literal::
	**Action** Name { Input + Input ---[ Rate = 1 ]---> Output }

Before we code our Actions, it is important that we figure out the
assumptions of our system. We defined the two Parts of our system to be
Hares and Lynx. This means we are assuming that our system consists
solely of Snowshoe Hares and Canada Lynx. No other animals are present
(or their presence has absolutely zero effect on the Hares-Lynx system).
Another assumption we will make for this simple example is that there
is unlimited food available for the Hares to eat. 

These two assumptions lead us to create four Actions for our Quest which
are based on the Lotka-Volterra model of predator-prey dynamics (see the
supplementary info at the end of this chapter for more information on
this model).

In qualitative terms, these Actions are:

1.	The Hares population increases due to the Hares breeding
2.  The Hares population decreases due to Lynx eating Hares
3.  The Lynx population increases due to Lynx breeding (to do so, they must consume enough Hares)
4.  The Lynx population decreases due to some Lynx dying of starvation

Earlier in this section we learned about the general map for an Action.
Let's convert our qualitative Actions into valid Evolvix Actions by
using the Action map. For further information on how we obtained the
coefficients and rates, see the supplementary info.

**Action 1**: The Hares population increases due to the Hares breeding

.. parsed-literal::
	 **Action** Hares_Breeding { 1 Hares ---[ Rate = 1.5 ]---> 2 Hares }

This Action states that on average at a rate of 1.5 times a year, one
Hares produces another Hares.

**Action 2**: The Hares population decreases due to Lynx killing Hares

.. parsed-literal::
	**Action** Lynx_Eating { 1 Hares + 1 Lynx ---[ Rate = 0.000225 ]---> 1 Lynx }

This Action states that on average at a rate of 0.00022 times a year,
one of the Lynx kills one of the Hares.

**Action 3**: The Lynx population increases due to Lynx eating Hares

.. parsed-literal::
	**Action** Lynx_Breeding { 1 Lynx + 1 Hares ---[ Rate = 0.000045 ]---> 2 Lynx }

This Action states that on average at a rate of 0.000045 times a year,
one of the Lynx consumes one of the Hares to produces an additional
Lynx. This may be confusing; note that this Action is very similar to
Action 2. This will also be addressed in the supplement. 

**Action 4**: The Lynx population decreases due to some Lynx dying from starvation

.. parsed-literal::
	**Action** Lynx_Dying { 1 Lynx ---[ Rate = 0.225]---> 0 Lynx }

This Action states that on average at a rate of 0.225 times year, a Lynx
will die from starvation. 

Now that we have defined all of our Actions, we only have one step
remaining: to define our simulation!

4. Define the Simulation
------------------------

The purpose of a Quest is to answer a Question about a biological
system. We asked the Question in step one. We converted our system into
a series of Parts and Actions in steps two and three. To complete our
Quest, we will **Simulate** our system in a manner that is sufficient to
answer our Question.

There are two broad classes of simulations in Evolvix: deterministic and
stochastic. Stochastic simulations include randomness while
deterministic simulations do not. This means that every time we run the
same deterministic simulation of the same system, we will get the same
results. For this tutorial, we will use a deterministic simulation.

Our Question asked: "how many Lynx and Hares will there be in five
years?". We will Simulate our system deterministically for five years to
answer this Question:

.. parsed-literal::
	**Simulate** deterministically until 5
	
And that's it! The Simulation we have defined is sufficient to answer
our Question. We have now completed our Quest!

Summary
-------

We began this lesson with a discussion of Evolvix and mathematical
modeling. We then discussed Quests and the procedure to construct one.
The four steps to create a Quest are:

1.	Define the Quest and Question
2.	Define the Initial Amounts of the Parts
3.	Define the Actions
4.	Define the Simulation 

Step one asks what we want to know about our biological system. Steps
two and three convert that system into a usable format. Step four
simulates the system to get us the information we want to know.

Let's look at the complete **Quest**:

.. parsed-literal::
	**Evolvix Quest** { **Question**: How many hares and lynx will there be in five years? }
	**Initial Amount** of Hares = 27000
	**Initial Amount** of Lynx = 8500
	**Action** Hares_Breeding { 1 Hares ---[ Rate = 1.5 ]---> 2 Hares }
	**Action** Lynx_Eating { 1 Hares + 1 Lynx ---[ Rate = 0.000225 ]---> 1 Lynx }
	**Action** Lynx_Breeding { 1 Lynx + 1 Hares ---[ Rate = 0.000045 ]---> 2 Lynx }
	**Action** Lynx_Dying { 1 Lynx ---[ Rate = 0.225]---> 0 Lynx }
	**Simulate** deterministically until 5


Supplementary Info
------------------

We used the Lotka-Volterra equations for predator-prey dynamics to create the Actions in this lesson. 

.. math::
	\frac{dHares}{dt} = (1.5 * Hares) - (0.000225* Hares * Lynx)
	

	\frac{dLynx}{dt} = (0.000045 * Hares * Lynx) - (0.225 * Lynx)

These equations were verified in the following paper:

Gause, G.F. 1935. *Experimental demonstration of Volterra's periodic
oscillations in the numbers of animals.* Journal of Experimental Biology
12: 44-48.

This is a pretty old model that was verified by a pretty old paper.
Hence these are relatively simple equations. We wanted to keep things
easy for this first lesson to greater facilitate your learning of
Evolvix. All of the other lessons in the documentation will use much
more recent models from much more recent papers.

Because the Lotka-Volterra model is so old, we were unable to find a
specific paper that describes the interaction between the Snowshoe Hare
and the Canada Lynx using that model. We were, however, able to find
long-term data that suggest that both Hare [1]_ and Lynx [2]_ populations
fluctuate in an 8-11 year cycle. It has also been verified that the Lynx
population cycle follows the Hare population cycle [3]_. We created our own
parameters for the Lotka-Volterra equations that created oscillations
similar to these 8-11 year experimentally-proven oscillations, using the
same population data that these papers used.

The four Actions in the paper are based off the four terms of the two
Lotka-Volterra equations.

The first term in the first equation, *1.5 * Hares* , corresponds with
the first Action: HaresBreeding. On average over the entire Hare
population, each Hare produces another Hare at a rate of 1.5.

You may have been confused by the similarity between the second and
third Actions; LynxEating and LynxBreeding, which correspond to the
second term of the first equation, *-0.000225 * Hares * Lynx* , and the
first term of the second equation *0.000045 * Hares * Lynx* ,
respectively. Whenever a Hare and a Lynx meet, the Lynx kills the Hare.
Both of these Actions describe this interaction. However, Lynx eat
Hares to use them as a energy source. Once they have consumed enough
Hares, they will have gathered enough energy to reproduce. The Action
HaresKilled states that a Lynx kills a Hare, but *does not* produce a
Lynx from this kill, at a rate of 0.000225. The Action LynxBreeding
states that a Lynx kills a hare, and *does* produce another Lynx from
this kill, at a rate of 0.000045. To simplify this explanation, look at
the ratio of the rates. 0.000225:0.000045 is the same as the ratio 5:1.
You can think of these two Actions together as: it takes six Hares for a
Lynx to gather enough energy to reproduce.

The second term of the second equation  *0.225 * Lynx* corresponds with
the fourth Action: LynxDying. When a Lynx fails to consume any Hares, it
will die. On average over the entire Lynx population, a Lynx dies at a
rate of 0.225.

.. [1] MacLulich DA (1957) The place of change in population processes. Journal of Wildlife Management 21: 293-299.'

.. [2] Elton C, Nicholson M (1942) The ten-year cycle in the numbers of the lynx in Canada. Journal of Animal Ecology 11: 215-244.

.. [3] Tyson R, Haines S, Hodges KE (2010) Modelling the Canada lynx and snowshoe hare population cycle: the role of specialist predators. Theoretical Ecology 3: 97-111. 