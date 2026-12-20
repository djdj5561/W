# Product

<!-- impeccable:product-schema 1 -->

## Platform

web

## Stack

delegated: standalone HTML, CSS, and JavaScript prototype for rapid review; production platform and OpenHarmony implementation remain undecided.

## Users

- Around 600 employees submit expense claims.
- Three finance reviewers review claims for a 600-person manufacturing company.
- The finance department leads the project.

## Product Purpose

Help employees submit complete expense claims and help finance reviewers identify missing information and policy exceptions before updating the finance system. Success must be measured against the current manual review process.

## Positioning

The proposed assistant combines document extraction, deterministic policy checks, and a human finance review queue. AI results support the reviewer; they do not make final payment decisions.

## Operating Context

- Approximately 2,400 claims per month, or about 110 per working day.
- Claim images are stored in the cloud; the finance system is on the company intranet.
- Sanitized data may use cloud APIs.

## Capabilities and Constraints

- First prototype covers employee submission, finance review, and review status.
- Sensitive data and the finance system remain in the intranet.
- Any cloud model call must use sanitized data.
- Real finance-system APIs, policy rules, field schema, and data-retention requirements are not yet supplied.
- All records in the prototype are synthetic and must be labeled as demonstration data.

## Evidence on Hand

- Project one-page brief supplied in the conversation: 600-person manufacturing company, 600 submitters, 3 finance reviewers, 2,400 monthly claims, cloud-stored images, intranet finance system, sanitized cloud API allowed.
- No real claim samples, policy manual, interface documentation, logo, or personal profile supplied. Do not invent them.

## Product Principles

- Make missing information and policy evidence visible to people who review a claim.
- Keep a human reviewer in control of financial decisions.
- Keep sensitive data inside the permitted boundary.
- Make actions and outcomes traceable.
