<a name="profile-top"></a>

<p align="center"><picture>
  <source media="(max-width: 600px) and (prefers-reduced-motion: reduce)" srcset="image/tide/khang-phone-still.webp">
  <source media="(max-width: 600px)" srcset="image/tide/khang-phone.webp">
  <source media="(prefers-reduced-motion: reduce)" srcset="image/tide/khang-still.webp">
  <img src="image/tide/khang.webp" width="100%" alt="Khang Nguyen (KhangDS) · Data science and ML engineering. A plane comes into focus, attention connects words, and an agent climbs a reward landscape.">
</picture></p>

I’m Khang, a master’s student in data science at the University of Science, VNU-HCM. I study how vision models find objects without labeled outlines and why AI graders tend to score correctness and coherence together.

<p align="center">
<a href="mailto:gausseuler159357@gmail.com"><img src="image/tide/email.svg" alt="Email" width="120"></a>
<a href="https://www.linkedin.com/in/khang-nguyen-hoang-92ba6319/"><img src="image/tide/linkedin.svg" alt="LinkedIn" width="120"></a>
<a href="https://orcid.org/0009-0008-8043-420X"><img src="image/tide/orcid.svg" alt="ORCID" width="120"></a>
<a href="https://www.youtube.com/channel/UCDaMCgFdUyYMoJd561c3ccw"><img src="image/tide/youtube.svg" alt="YouTube" width="120"></a>
</p>

<!-- PROJECTS_START -->

## Selected work

[Download the 30s reel (MP4, 1080p)](https://github.com/khang3004/khang3004/raw/main/image/film/selected-work.mp4)

<a href="https://github.com/nhanvu10092001/DINOv1"><picture><source media="(max-width: 600px) and (prefers-reduced-motion: reduce)" srcset="image/film/dino-phone-still.webp"><source media="(max-width: 600px)" srcset="image/film/dino-phone.webp"><source media="(prefers-reduced-motion: reduce)" srcset="image/film/dino-still.webp"><img src="image/film/dino.webp" alt="Dr. DINO · An airplane, its attention map and the resulting object mask"></picture></a>

**[Dr. DINO](https://github.com/nhanvu10092001/DINOv1)** · [Paper](https://github.com/nhanvu10092001/DINOv1/blob/main/papers/dr_dino.pdf) · [Ablation results](https://github.com/nhanvu10092001/DINOv1/blob/main/output/ablation_2x2_results.csv)

The model never saw a labeled mask during training. I implemented the Dr. GRPO loss and training loop, then ran a 2×2 experiment to separate the effects of the architecture and the training method. In ten epochs, our sparse model’s policy mIoU on PASCAL VOC 2012 rose from **30.79% to 40.91%**.

<a href="https://github.com/khang3004/MultiColinearityReward_SYSTEM1CloudFlare"><picture><source media="(max-width: 600px) and (prefers-reduced-motion: reduce)" srcset="image/film/clef-phone-still.webp"><source media="(max-width: 600px)" srcset="image/film/clef-phone.webp"><source media="(prefers-reduced-motion: reduce)" srcset="image/film/clef-still.webp"><img src="image/film/clef.webp" alt="Clef-9B · Six pairs of scoring criteria, with mean absolute correlations of 0.195 for people and 0.627 for Clef"></picture></a>

**[Clef-9B audit](https://github.com/khang3004/MultiColinearityReward_SYSTEM1CloudFlare)** · [Demo](https://seminar.multicolinearitykhangds.workers.dev/) · [Report (VI)](https://github.com/khang3004/MultiColinearityReward_SYSTEM1CloudFlare/blob/main/r_analysis/final_report.pdf)

I compared human and model ratings of **2,000 HelpSteer2 responses**. Clef’s scores tracked each other more closely. Across four criteria, the mean absolute correlation on the training set was **0.627 for Clef and 0.195 for people**. Try changing a weight in the demo to see when the winning answer switches.

<a href="https://github.com/khang3004/NeuralSymbolic_OmniIPS_Knowledge_Representation_Playground"><picture><source media="(max-width: 600px) and (prefers-reduced-motion: reduce)" srcset="image/film/geoips-phone-still.webp"><source media="(max-width: 600px)" srcset="image/film/geoips-phone.webp"><source media="(prefers-reduced-motion: reduce)" srcset="image/film/geoips-still.webp"><img src="image/film/geoips.webp" alt="GeoIPS · The three perpendicular projections of a moving point stay on the Simson line"></picture></a>

**[GeoIPS](https://github.com/khang3004/NeuralSymbolic_OmniIPS_Knowledge_Representation_Playground)** · [See the proof](https://github.com/khang3004/NeuralSymbolic_OmniIPS_Knowledge_Representation_Playground/blob/main/assets/demo_simson_line_collinear_proof.png) · [Problem 13](https://github.com/khang3004/NeuralSymbolic_OmniIPS_Knowledge_Representation_Playground/blob/main/geometry_test_suite.md#problem-13-simson-line-theorem)

Follow the green point around the circle. Its three projections stay on the orange line. GeoIPS reads the problem in Vietnamese and uses geometric rules to prove `Collinear(X, Y, Z)`.

<a href="https://github.com/khang3004/Edu_Omni_MyMind"><picture><source media="(max-width: 600px) and (prefers-reduced-motion: reduce)" srcset="image/film/edumind-phone-still.webp"><source media="(max-width: 600px)" srcset="image/film/edumind-phone.webp"><source media="(prefers-reduced-motion: reduce)" srcset="image/film/edumind-still.webp"><img src="image/film/edumind.webp" alt="EduMIND · A lecture switches from Vietnamese to English mid-sentence"></picture></a>

**[EduMIND](https://github.com/khang3004/Edu_Omni_MyMind)** · [Transcription](https://github.com/khang3004/Edu_Omni_MyMind/blob/main/edumind/modules/speech_processor.py) · [Retrieval](https://github.com/khang3004/Edu_Omni_MyMind/blob/main/edumind/modules/rag_engine.py)

A lecturer switches to English for two words, **attention mechanism**, then goes straight back to Vietnamese. EduMIND uses Whisper to transcribe the lecture and Qdrant to find the passage and the matching slide.

<a href="https://github.com/khang3004/AgentSQL-Asym"><picture><source media="(max-width: 600px) and (prefers-reduced-motion: reduce)" srcset="image/film/agentsql-phone-still.webp"><source media="(max-width: 600px)" srcset="image/film/agentsql-phone.webp"><source media="(prefers-reduced-motion: reduce)" srcset="image/film/agentsql-still.webp"><img src="image/film/agentsql.webp" alt="AgentSQL · A BIRD question about the ratio of customers paying in EUR to those paying in CZK"></picture></a>

**[AgentSQL](https://github.com/khang3004/AgentSQL-Asym)** · [Two queries](https://github.com/khang3004/AgentSQL-Asym/blob/main/results/master_pipeline_evaluation.json#L2-L13) · [Workflow](https://github.com/khang3004/AgentSQL-Asym/blob/main/src/text2sql_agent/workflow/agent_workflow.py)

On **BIRD question 1471**, the reference query counts customers with `IIF`. The agent used `CASE WHEN` and got the same EUR-to-CZK ratio. If a query fails, the agent uses the database error to revise it.

<details>
<summary>Five more projects</summary>

- [Gaussian mixtures](https://github.com/khang3004/gmm-imputation-clustering) · Cluster incomplete data and estimate missing values.
- [DataAnalysis Agent](https://github.com/khang3004/DataAnalysis_Agent) · Ask questions about a CSV and plot the results.
- [Vietnamese financial news](https://github.com/khang3004/FINANCIAL-SENTIMENT-ANALYSIS-onVietnamese-Stock-Market-Headlines) · Classify sentiment in stock market headlines.
- [Hotel reviews](https://github.com/khang3004/Comprehensive-ML-DL-Approaches-for-Hotel-Room-Review-Score-Prediction) · Predict review scores for hotels in Ho Chi Minh City.
- [Artist revenue](https://github.com/khang3004/artist-revenue-management-project) · Track earnings and payouts for artists.

</details>

## Core tools

<p>
<a href="https://www.python.org/"><img src="image/stack/python.svg" alt="Python" width="124" /></a>
<a href="https://www.r-project.org/"><img src="image/stack/r.svg" alt="R" width="124" /></a>
<a href="https://pytorch.org/"><img src="image/stack/pytorch.svg" alt="PyTorch" width="124" /></a>
<a href="https://scikit-learn.org/"><img src="image/stack/scikitlearn.svg" alt="scikit-learn" width="124" /></a>
<a href="https://numpy.org/"><img src="image/stack/numpy.svg" alt="NumPy" width="124" /></a>
<a href="https://pandas.pydata.org/"><img src="image/stack/pandas.svg" alt="pandas" width="124" /></a>
</p>

<details>
<summary>Full tech stack by category</summary>

### Modeling and visualization

<p>
<a href="https://jupyter.org/"><img src="image/stack/jupyter.svg" alt="Jupyter" width="124" /></a>
<a href="https://www.tidyverse.org/"><img src="image/stack/tidyverse.svg" alt="tidyverse" width="124" /></a>
<a href="https://matplotlib.org/"><img src="image/stack/matplotlib.svg" alt="Matplotlib" width="124" /></a>
<a href="https://seaborn.pydata.org/"><img src="image/stack/seaborn.svg" alt="Seaborn" width="124" /></a>
<a href="https://quarto.org/"><img src="image/stack/quarto.svg" alt="Quarto" width="124" /></a>
<a href="https://threejs.org/"><img src="image/stack/threejs.svg" alt="Three.js" width="124" /></a>
<a href="https://huggingface.co/"><img src="image/stack/huggingface.svg" alt="Hugging Face" width="124" /></a>
<a href="https://github.com/opencv/opencv"><img src="image/stack/opencv.svg" alt="OpenCV" width="124" /></a>
<a href="https://onnx.ai/"><img src="image/stack/onnx.svg" alt="ONNX" width="124" /></a>
<a href="https://vllm.ai/"><img src="image/stack/vllm.svg" alt="vLLM" width="124" /></a>
<a href="https://developer.apple.com/documentation/metalperformanceshaders"><img src="image/stack/apple.svg" alt="Apple MPS" width="124" /></a>
<a href="https://streamlit.io/"><img src="image/stack/streamlit.svg" alt="Streamlit" width="124" /></a>
</p>

### Languages, APIs and agents

<p>
<a href="https://developer.mozilla.org/en-US/docs/Web/JavaScript"><img src="image/stack/javascript.svg" alt="JavaScript" width="124" /></a>
<a href="https://www.oracle.com/java/"><img src="image/stack/java.svg" alt="Java" width="124" /></a>
<a href="https://swift.org/"><img src="image/stack/swift.svg" alt="Swift" width="124" /></a>
<a href="https://fastapi.tiangolo.com/"><img src="image/stack/fastapi.svg" alt="FastAPI" width="124" /></a>
<a href="https://www.langchain.com/langgraph"><img src="image/stack/langgraph.svg" alt="LangGraph" width="124" /></a>
<a href="https://www.langchain.com/"><img src="image/stack/langchain.svg" alt="LangChain" width="124" /></a>
<a href="https://www.langchain.com/langsmith"><img src="image/stack/langsmith.svg" alt="LangSmith" width="124" /></a>
<a href="https://www.langflow.org/"><img src="image/stack/langflow.svg" alt="Langflow" width="124" /></a>
<a href="https://n8n.io/"><img src="image/stack/n8n.svg" alt="n8n" width="124" /></a>
<a href="https://groq.com/"><img src="image/stack/groq.svg" alt="Groq" width="124" /></a>
<a href="https://modelcontextprotocol.io/"><img src="image/stack/modelcontextprotocol.svg" alt="MCP" width="124" /></a>
<a href="https://a2a-protocol.org/"><img src="image/stack/a2a.svg" alt="A2A Protocol" width="124" /></a>
</p>

### Databases and data platforms

<p>
<a href="https://www.postgresql.org/"><img src="image/stack/postgresql.svg" alt="PostgreSQL" width="124" /></a>
<a href="https://www.mysql.com/"><img src="image/stack/mysql.svg" alt="MySQL" width="124" /></a>
<a href="https://www.sqlite.org/"><img src="image/stack/sqlite.svg" alt="SQLite" width="124" /></a>
<a href="https://www.mongodb.com/"><img src="image/stack/mongodb.svg" alt="MongoDB" width="124" /></a>
<a href="https://neo4j.com/"><img src="image/stack/neo4j.svg" alt="Neo4j" width="124" /></a>
<a href="https://redis.io/"><img src="image/stack/redis.svg" alt="Redis" width="124" /></a>
<a href="https://www.trychroma.com/"><img src="image/stack/chroma.svg" alt="Chroma" width="124" /></a>
<a href="https://milvus.io/"><img src="image/stack/milvus.svg" alt="Milvus" width="124" /></a>
<a href="https://qdrant.tech/"><img src="image/stack/qdrant.svg" alt="Qdrant" width="124" /></a>
<a href="https://cassandra.apache.org/"><img src="image/stack/cassandra.svg" alt="Cassandra" width="124" /></a>
<a href="https://spark.apache.org/"><img src="image/stack/apachespark.svg" alt="Apache Spark" width="124" /></a>
<a href="https://www.databricks.com/"><img src="image/stack/databricks.svg" alt="Databricks" width="124" /></a>
</p>

### Training, infrastructure and development

<p>
<a href="https://mlflow.org/"><img src="image/stack/mlflow.svg" alt="MLflow" width="124" /></a>
<a href="https://www.ray.io/"><img src="image/stack/ray.svg" alt="Ray" width="124" /></a>
<a href="https://www.docker.com/"><img src="image/stack/docker.svg" alt="Docker" width="124" /></a>
<a href="https://aws.amazon.com/s3/"><img src="image/stack/s3.svg" alt="Amazon S3" width="124" /></a>
<a href="https://workers.cloudflare.com/"><img src="image/stack/cloudflareworkers.svg" alt="CF Workers" width="124" /></a>
<a href="https://www.rabbitmq.com/"><img src="image/stack/rabbitmq.svg" alt="RabbitMQ" width="124" /></a>
<a href="https://git-scm.com/"><img src="image/stack/git.svg" alt="Git" width="124" /></a>
<a href="https://github.com/features/actions"><img src="image/stack/githubactions.svg" alt="GitHub Actions" width="124" /></a>
<a href="https://www.kernel.org/"><img src="image/stack/linux.svg" alt="Linux" width="124" /></a>
<a href="https://developer.apple.com/xcode/"><img src="image/stack/xcode.svg" alt="Xcode" width="124" /></a>
<a href="https://ngrok.com/"><img src="image/stack/ngrok.svg" alt="ngrok" width="124" /></a>
<a href="https://www.postman.com/"><img src="image/stack/postman.svg" alt="Postman" width="124" /></a>
</p>

</details>

<!-- PROJECTS_END -->

<p align="center">I follow Barça and Messi. My playlists are mostly Vietnamese rap and V-pop.</p>

<p align="center"><a href="#user-content-profile-top"><img src="image/tide/return.svg" alt="Back to top" width="100%"></a></p>
